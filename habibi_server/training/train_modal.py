"""
Fine-tune the Habibi-TTS Specialized MAR (Moroccan, Apache-2.0) checkpoint on your own
single-speaker dataset, on a Modal GPU.

Prerequisite: the prepared dataset folder (wavs/ + metadata.csv with *relative* names is fine,
this script rewrites the paths) next to this file, e.g.  training/dataset/

Run from the Replit Shell (inside habibi_server/training):
    python3 -m modal run train_modal.py                 # fine-tune (default settings)
    python3 -m modal run train_modal.py --updates 3000  # change training length

Checkpoints are saved in the Modal volume "habibi-finetune" under /ft/ckpts/<dataset_name>/.
"""

import os

import modal

DATASET_NAME = "tamgharbit"
BASE_CKPT = "hf://SWivid/Habibi-TTS/Specialized/MAR/model_100000.safetensors"
BASE_VOCAB = "hf://SWivid/Habibi-TTS/Specialized/MAR/vocab.txt"

here = os.path.dirname(os.path.abspath(__file__))

image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("ffmpeg", "git")
    .pip_install(
        "habibi-tts",
        "torch==2.8.0",
        "torchaudio==2.8.0",
        "torchvision==0.23.0",
        "bitsandbytes",
    )
    .env({"HF_HOME": "/ft/hf", "CACHED_PATH_CACHE_ROOT": "/ft/cached_path"})
    .add_local_dir(os.path.join(here, "dataset"), "/dataset")
)

app = modal.App("habibi-finetune")
vol = modal.Volume.from_name("habibi-finetune", create_if_missing=True)


@app.function(image=image, gpu="A100-80GB", volumes={"/ft": vol}, timeout=6 * 3600)
def train(updates: int = 2500, lr: float = 1e-5, batch_frames: int = 19200):
    import json
    import shutil
    import subprocess
    from importlib.resources import files

    from cached_path import cached_path

    # F5-TTS looks for  <pkg>/../../data/<name>_custom  and saves to  <pkg>/../../ckpts/<name>
    root = os.path.abspath(str(files("f5_tts").joinpath("../..")))
    for sub in ("data", "ckpts"):
        target = f"/ft/{sub}"
        os.makedirs(target, exist_ok=True)
        link = os.path.join(root, sub)
        if not os.path.islink(link):
            shutil.rmtree(link, ignore_errors=True)
            os.symlink(target, link)

    # 1) metadata with absolute paths
    meta = "/tmp/metadata.csv"
    with open("/dataset/metadata.csv", encoding="utf-8") as fin, open(meta, "w", encoding="utf-8") as fout:
        fout.write("audio_file|text\n")
        for line in list(fin)[1:]:
            if "|" not in line:
                continue
            path, text = line.rstrip("\n").split("|", 1)
            fout.write(f"/dataset/wavs/{os.path.basename(path)}|{text.strip()}\n")

    # 2) arrow dataset
    data_dir = f"/ft/data/{DATASET_NAME}_custom"
    shutil.rmtree(data_dir, ignore_errors=True)
    subprocess.run(
        ["python", "-m", "f5_tts.train.datasets.prepare_csv_wavs", meta, data_dir, "--pretrain"], check=True
    )
    durations = json.load(open(f"{data_dir}/duration.json"))["duration"]
    total_sec = sum(durations)
    print(f"dataset: {len(durations)} clips, {total_sec / 60:.1f} min")

    # 3) epochs needed for the requested number of updates
    frames_per_sec = 24000 / 256
    updates_per_epoch = max(1, int(total_sec * frames_per_sec / batch_frames))
    epochs = max(1, -(-updates // updates_per_epoch))
    print(f"~{updates_per_epoch} updates/epoch -> {epochs} epochs")

    ckpt = str(cached_path(BASE_CKPT))
    vocab = str(cached_path(BASE_VOCAB))

    cmd = [
        "f5-tts_finetune-cli",
        "--exp_name", "F5TTS_v1_Base",
        "--dataset_name", DATASET_NAME,
        "--finetune",
        "--pretrain", ckpt,
        "--tokenizer", "custom",
        "--tokenizer_path", vocab,
        "--learning_rate", str(lr),
        "--batch_size_per_gpu", str(batch_frames),
        "--batch_size_type", "frame",
        "--max_samples", "64",
        "--epochs", str(epochs),
        "--num_warmup_updates", str(min(500, updates // 10)),
        "--save_per_updates", str(max(250, updates // 5)),
        "--last_per_updates", "250",
        "--keep_last_n_checkpoints", "5",
    ]
    print(" ".join(cmd))
    subprocess.run(cmd, check=True)
    vol.commit()
    print("checkpoints:", os.listdir(f"/ft/ckpts/{DATASET_NAME}"))


@app.local_entrypoint()
def main(updates: int = 2500, lr: float = 1e-5):
    train.remote(updates=updates, lr=lr)
