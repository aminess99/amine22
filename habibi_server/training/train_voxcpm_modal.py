"""
LoRA fine-tune of VoxCPM2 (openbmb, Apache-2.0, 48 kHz) on our Darija dataset, on a Modal GPU.

Uses the same prepared dataset as the Habibi fine-tune (training/dataset: wavs/ + metadata.csv).

Run from the Replit Shell (inside habibi_server/training):
    python3 -m modal run --detach train_voxcpm_modal.py
    python3 -m modal run --detach train_voxcpm_modal.py --steps 1500   # longer

LoRA checkpoints land in the Modal volume "voxcpm-finetune" under /vft/ckpts/darija/
(step_0000250/, ..., latest/). The VoxCPM server (voxcpm_api.py) loads /vft/ckpts/darija/latest.
"""

import os

import modal

VOXCPM_GIT = "https://github.com/OpenBMB/VoxCPM.git"
here = os.path.dirname(os.path.abspath(__file__))

image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("ffmpeg", "git")
    .run_commands(f"git clone --depth 1 {VOXCPM_GIT} /voxcpm", "pip install -e /voxcpm tensorboardX")
    .env({"HF_HOME": "/vft/hf"})
    .add_local_dir(os.path.join(here, "dataset"), "/dataset")
)

app = modal.App("voxcpm-finetune")
vol = modal.Volume.from_name("voxcpm-finetune", create_if_missing=True)


@app.function(image=image, gpu="A100-80GB", volumes={"/vft": vol}, timeout=6 * 3600)
def train(steps: int = 1000, lr: float = 1e-4, rank: int = 32):
    import json
    import subprocess

    from huggingface_hub import snapshot_download

    base = "/vft/VoxCPM2"
    if not os.path.exists(os.path.join(base, "config.json")):
        snapshot_download("openbmb/VoxCPM2", local_dir=base)
        vol.commit()

    # 1) manifest: jsonl {"audio", "text"}
    manifest = "/tmp/train.jsonl"
    n = 0
    with open("/dataset/metadata.csv", encoding="utf-8") as fin, open(manifest, "w", encoding="utf-8") as fout:
        for line in list(fin)[1:]:
            if "|" not in line:
                continue
            path, text = line.rstrip("\n").split("|", 1)
            if text.strip():
                fout.write(json.dumps({"audio": f"/dataset/wavs/{os.path.basename(path)}", "text": text.strip()},
                                      ensure_ascii=False) + "\n")
                n += 1
    print(f"manifest: {n} clips")

    # 2) config (based on conf/voxcpm_v2/voxcpm_finetune_lora.yaml)
    save = "/vft/ckpts/darija"
    cfg = f"""pretrained_path: {base}
train_manifest: {manifest}
val_manifest: null
sample_rate: 16000
out_sample_rate: 48000
batch_size: 2
grad_accum_steps: 8
num_workers: 4
preprocessing_num_workers: 4
num_iters: {steps}
log_interval: 10
valid_interval: {steps}
save_interval: 250
learning_rate: {lr}
weight_decay: 0.01
warmup_steps: {min(100, steps // 10)}
max_steps: {steps}
max_batch_tokens: 8192
max_grad_norm: 1.0
save_path: {save}
tensorboard: /vft/logs/darija
lambdas:
  loss/diff: 1.0
  loss/stop: 1.0
lora:
  enable_lm: true
  enable_dit: true
  enable_proj: false
  r: {rank}
  alpha: {rank}
  dropout: 0.0
"""
    with open("/tmp/lora.yaml", "w") as f:
        f.write(cfg)
    print(cfg)

    subprocess.run(
        ["python", "scripts/train_voxcpm_finetune.py", "--config_path", "/tmp/lora.yaml"], cwd="/voxcpm", check=True
    )
    vol.commit()
    print("checkpoints:", sorted(os.listdir(save)))


@app.local_entrypoint()
def main(steps: int = 1000, lr: float = 1e-4, rank: int = 32):
    train.remote(steps=steps, lr=lr, rank=rank)
