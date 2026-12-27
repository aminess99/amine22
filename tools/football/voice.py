"""يسجل تعليق المباراة بالعربية والإنجليزية في ملفين صغيرين: public/football/a/voice-{ar,en}.bin
pip install piper-tts faster-whisper scipy ; ffmpeg
كل جملة تُسجَّل عدة مرات، ويُختار أوضح تسجيل بالتعرف الآلي على الكلام (Whisper small).
الأصوات (Piper): ar_JO-clartts-medium (بيانات ClArTTS، رخصة CC BY 4.0) ، en_US-joe-medium (CC0)
  python3 voice.py <مجلد الأصوات> ../../public/football/a
الملف: طول الفهرس (uint32) + فهرس JSON {مفتاح: [بداية, طول]} + مقاطع MP3 متتالية."""
import sys, os, json, struct, wave, tempfile, subprocess, re, difflib
AR = {
 'start': ['وَيُطْلِقُ الحَكَمُ صَافِرَةَ البِدَايَةْ.', 'اِنْطَلَقَتِ المُبَارَاةْ!', 'أَهْلًا بِكُمْ. بَدَأَ اللِّقَاءْ.'],
 'night': ['لَيْلَةٌ جَمِيلَةٌ تَحْتَ الأَضْوَاءْ.'], 'day': ['شَمْسٌ مُشْرِقَةٌ فَوْقَ المَلْعَبْ.'], 'rain': ['المَطَرُ يَتَسَاقَطْ، وَالكُرَةُ سَتَكُونُ سَرِيعَةْ.', 'أَرْضِيَّةٌ مُبَلَّلَةٌ اللَّيْلَةْ.'],
 'goal': ['هَدَفٌ! هَدَفٌ رَائِعْ!', 'هَدَفْ! يَا لَهَا مِنْ كُرَةْ!', 'فِي الشِّبَاكْ! هَدَفٌ جَمِيلْ!', 'هَدَفْ! الجُمْهُورُ يَحْتَفِلْ!', 'سَجَّلَ الهَدَفْ! يَا لَهُ مِنْ لَاعِبْ!'],
 'far': ['هَدَفٌ مِنْ مَسَافَةٍ بَعِيدَةْ! تَسْدِيدَةٌ مُذْهِلَةْ!'], 'headgoal': ['ضَرْبَةُ رَأْسٍ، وَهَدَفْ!'], 'own': ['يَا لِلْأَسَفْ! هَدَفٌ عَكْسِيّْ!'],
 'equal': ['عَادَتِ المُبَارَاةُ إِلَى التَّعَادُلْ!'], 'lead': ['وَيَتَقَدَّمُ فِي النَّتِيجَةْ!'], 'late': ['هَدَفٌ فِي الدَّقَائِقِ الأَخِيرَةْ!'], 'hat': ['ثَلَاثَةُ أَهْدَافٍ فِي مُبَارَاةٍ وَاحِدَةْ!'],
 'shot': ['وَيُسَدِّدُ الكُرَةْ!', 'تَسْدِيدَةْ!', 'يُجَرِّبُ حَظَّهْ!'], 'save': ['تَصَدٍّ رَائِعٌ مِنَ الحَارِسْ!', 'الحَارِسُ يُنْقِذُ المَرْمَى!', 'أَبْعَدَهَا الحَارِسْ!', 'يَا لَهُ مِنْ تَصَدٍّ!'],
 'catch': ['الكُرَةُ بَيْنَ يَدَيِ الحَارِسْ.', 'سَهْلَةٌ لِلْحَارِسْ.'], 'punch': ['يُبْعِدُهَا الحَارِسُ بِقَبْضَتِهْ!'], 'spill': ['الكُرَةُ تُفْلِتُ مِنَ الحَارِسْ!'], 'rush': ['خُرُوجٌ مُوَفَّقٌ مِنَ الحَارِسْ.'],
 'wide': ['خَارِجَ المَرْمَى.', 'مَرَّتْ بِجَانِبِ القَائِمْ!', 'فُرْصَةٌ ضَائِعَةْ!'], 'over': ['فَوْقَ العَارِضَةْ!'], 'post': ['القَائِمُ يَرُدُّ الكُرَةْ!', 'فِي القَائِمْ! يَا لَلْحَظّْ!'],
 'corner': ['رَكْلَةٌ رُكْنِيَّةٌ الآنْ.', 'رُكْنِيَّةٌ، وَفُرْصَةٌ خَطِيرَةْ.'], 'foul': ['خَطَأْ، وَرَكْلَةٌ حُرَّةْ.', 'الحَكَمُ يَحْتَسِبُ مُخَالَفَةْ.'], 'yellow': ['بِطَاقَةٌ صَفْرَاءْ!'], 'red': ['بِطَاقَةٌ حَمْرَاءْ! طَرْدْ!'],
 'pen': ['رَكْلَةُ جَزَاءْ!'], 'offside': ['هَذَا تَسَلُّلٌ وَاضِحْ.', 'رَايَةُ الحَكَمِ مَرْفُوعَةْ، تَسَلُّلْ.'], 'sub': ['تَبْدِيلٌ فِي صُفُوفِ الفَرِيقْ.'],
 'tackle': ['قَطْعٌ مُمْتَازْ!', 'دِفَاعٌ قَوِيّْ!', 'اِسْتَعَادَ الكُرَةْ.'], 'skill': ['مَهَارَةٌ جَمِيلَةْ!', 'مُرَاوَغَةٌ رَائِعَةْ!'], 'through': ['تَمْرِيرَةٌ خَلْفَ الدِّفَاعْ!'], 'cross': ['كُرَةٌ عَرْضِيَّةْ!'], 'counter': ['هَجْمَةٌ مُرْتَدَّةٌ سَرِيعَةْ!'],
 'with': ['الكُرَةُ مَعْ', 'وَالآنَ مَعْ'], 'chance': ['فُرْصَةٌ خَطِيرَةْ!'], 'quiet': ['يُحَاوِلُونَ إِيجَادَ المَسَاحَةْ.', 'المُبَارَاةُ مُتَوَازِنَةْ.', 'صَبْرٌ فِي بِنَاءِ الهَجْمَةْ.'],
 'half': ['نِهَايَةُ الشَّوْطِ الأَوَّلْ.'], 'second': ['بَدَأَ الشَّوْطُ الثَّانِي.'], 'win': ['اِنْتَهَتِ المُبَارَاةْ! فَوْزٌ مُسْتَحَقّْ!'], 'lose': ['اِنْتَهَتِ المُبَارَاةْ. حَظًّا أَوْفَرَ فِي المَرَّةِ القَادِمَةْ.'], 'draw': ['اِنْتَهَتِ المُبَارَاةُ بِالتَّعَادُلْ.'],
 'extra': ['سَنَذْهَبُ إِلَى الوَقْتِ الإِضَافِيّْ.'], 'pens': ['رَكَلَاتُ التَّرْجِيحْ! مَنْ يَفُوزْ؟'], 'pgoal': ['سَجَّلَهَا!', 'رَكْلَةٌ مُتْقَنَةْ!'], 'pmiss': ['أَضَاعَهَا!'], 'replay': ['لِنُشَاهِدِ الإِعَادَةْ.'],
 'call': ['أَنَا هُنَا!', 'مَرِّرْ!', 'إِلَيَّ!'], 'mark': ['اِنْتَبِهْ!', 'أَغْلِقُوا المَسَاحَةْ!'],
}
EN = {
 'start': ['And we are under way!', 'The referee blows the whistle. Here we go!', 'Welcome to the match.'], 'night': ['A beautiful night under the lights.'], 'day': ['Lovely sunshine over the stadium.'], 'rain': ['The rain is coming down. The ball will move quickly.', 'A wet pitch today.'],
 'goal': ['Goal! What a goal!', "It's in the net!", 'Goal! Brilliant finish!', 'He scores! The crowd goes wild!', 'Goal! What a player!'], 'far': ['What a strike from distance! Goal!'], 'headgoal': ['A great header, and a goal!'], 'own': ['Oh no! An own goal!'],
 'equal': ['We are level again!'], 'lead': ['And they take the lead!'], 'late': ['A goal in the final minutes!'], 'hat': ['A hat trick! Incredible!'], 'shot': ['He shoots!', 'The shot!', 'He tries his luck!'], 'save': ['Great save by the keeper!', 'The goalkeeper keeps it out!', 'What a save!', 'Pushed away!'],
 'catch': ['Safe in the hands of the keeper.', 'Easy for the goalkeeper.'], 'punch': ['The keeper punches it clear!'], 'spill': ['The keeper drops it!'], 'rush': ['Good work from the keeper, coming off his line.'], 'wide': ['Wide of the goal.', 'Just past the post!', 'A chance wasted!'], 'over': ['Over the bar!'], 'post': ['Off the post!', 'It hits the post! So unlucky!'],
 'corner': ['Corner kick.', 'A corner, and a chance here.'], 'foul': ['Foul. Free kick.', 'The referee gives a free kick.'], 'yellow': ['Yellow card!'], 'red': ['Red card! He is off!'], 'pen': ['Penalty!'], 'offside': ['Offside.', 'The flag is up. Offside.'], 'sub': ['A substitution here.'],
 'tackle': ['Great tackle!', 'Strong defending!', 'He wins the ball back.'], 'skill': ['Lovely skill!', 'Beautiful footwork!'], 'through': ['A pass behind the defence!'], 'cross': ['Here is the cross!'], 'counter': ['A quick counter attack!'], 'with': ['The ball is with', 'Now it is'], 'chance': ['A dangerous chance!'], 'quiet': ['They are looking for space.', 'It is an even game.', 'Patient build up play.'],
 'half': ['Half time.'], 'second': ['The second half begins.'], 'win': ['Full time! A deserved victory!'], 'lose': ['Full time. Better luck next time.'], 'draw': ['It ends in a draw.'], 'extra': ['We are going to extra time.'], 'pens': ['Penalty shootout! Who will win?'], 'pgoal': ['He scores!', 'Perfect penalty!'], 'pmiss': ['Missed!'], 'replay': ["Let's see that again."],
 'call': ['Here!', 'Pass it!', 'To me!'], 'mark': ['Watch out!', 'Close him down!'],
}
ENN = {'ar': 'Suhail Anwar Riyad Marwan Tariq Walid Hisham Nabil Zakaria Fouad Ilyas Karim Sami Munir Adil Badr Ayman Jawad Lutfi', 'af': 'Mamadou Sheikhou Obi Emeka Babacar Kofi Lamine Teddy Ousmane Jibril Seydou Issa Chidi Moussa Ibrahima Kwaku Amadi Suleiman Boubacar', 'la': 'Bruno Thiago Mateo Rafa Lucas Diego Santi Kaio Nico Andre Fabio Enzo Marco Leo Hector Dani Ricardo Alvaro Joao', 'eu': 'Adrian Luka Hugo Max Oliver Victor Martin Julian Thomas Daniel Noah Paul Simon Alex Henrik Louis Theo Karl Anton', 'as': 'Haru Kenji Ryo Sora Takumi Yuta Daiki Kaito Ren Shun Nobu Akira Jin Masao Tomoki Ken Shota Hiro Naoki'}
ENT = 'Morocco Egypt Algeria Tunisia,Saudi Arabia,Qatar Senegal Nigeria Brazil Argentina France Spain England Germany Portugal Japan'
VOW = {'طارق': 'طَارِقْ', 'هشام': 'هِشَامْ', 'عادل': 'عَادِلْ', 'بدر': 'بَدْرْ', 'أيمن': 'أَيْمَنْ', 'جواد': 'جَوَادْ', 'كريم': 'كَرِيمْ', 'وليد': 'وَلِيدْ', 'نبيل': 'نَبِيلْ', 'فؤاد': 'فُؤَادْ', 'سهيل': 'سُهَيْلْ', 'منير': 'مُنِيرْ', 'لطفي': 'لُطْفِي', 'مروان': 'مَرْوَانْ', 'رياض': 'رِيَاضْ', 'أنوار': 'أَنْوَارْ', 'سامي': 'سَامِي', 'زكرياء': 'زَكَرِيَّاءْ', 'إلياس': 'إِلْيَاسْ', 'نوح': 'نُوحْ', 'موسى': 'مُوسَى', 'سليمان': 'سُلَيْمَانْ', 'جبريل': 'جِبْرِيلْ', 'بوبكر': 'بُوبَكَرْ', 'كارل': 'كَارْلْ', 'بول': 'بُولْ', 'كين': 'كِينْ', 'رين': 'رِينْ', 'جين': 'جِينْ', 'شون': 'شُونْ', 'ماكس': 'مَاكْسْ', 'أنطون': 'أَنْطُونْ', 'مارتن': 'مَارْتِنْ', 'هنريك': 'هِنْرِيكْ', 'فيكتور': 'فِيكْتُورْ', 'لويس': 'لُوِيسْ', 'أليكس': 'أَلِيكْسْ', 'أوليفر': 'أُولِيفَرْ', 'أدريان': 'أَدْرِيَانْ', 'هيكتور': 'هِيكْتُورْ', 'إنزو': 'إِنْزُو', 'ألفارو': 'أَلْفَارُو', 'أندريه': 'أَنْدْرِيهْ', 'ليو': 'لِيُو', 'رافا': 'رَافَا', 'ماركو': 'مَارْكُو', 'سانتي': 'سَانْتِي', 'أوسمان': 'أُوسْمَانْ', 'إيمكا': 'إِيمِكَا', 'مامادو': 'مَامَادُو'}
norm = lambda t: re.sub(r'[^\w ]', '', re.sub('[\u064b-\u0652]', '', t).replace('أ', 'ا').replace('إ', 'ا').replace('ى', 'ي').replace('ة', 'ه')).lower().strip()
def listener():
    import numpy as np, scipy.io.wavfile as sw, scipy.signal as ss
    from faster_whisper import WhisperModel
    m = WhisperModel('small', device='cpu', compute_type='int8', download_root=os.environ.get('WHISPER_DIR'), cpu_threads=int(os.environ.get("THREADS", 2)))
    def score(f, text, lang):
        _, x = sw.read(f); x = ss.resample_poly(x / 32768., 320, 441).astype('float32'); s, _ = m.transcribe(np.pad(x, 4000), language=lang, beam_size=3)
        return difflib.SequenceMatcher(None, norm(text), norm(' '.join(q.text for q in s))).ratio()
    return score
def main(vd, out, langs='ar,en'):
    from piper import PiperVoice, SynthesisConfig
    src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../public/football/data.js'), encoding='utf8').read()
    names = {k: re.findall(r"'([^']+)'", v) for k, v in re.findall(r"^  (\w\w): \[(.*?)\],$", src.split('const NAMES')[1].split('};')[0], re.M)}; teams = re.findall(r"\{ id: '(\w+)', n: '([^']+)'", src)
    ent = [y for x in ENT.split(',') for y in ([x] if x == 'Saudi Arabia' else x.split())]; assert len(ent) == len(teams) == 16
    for lang, L, vn, sp in (('ar', AR, 'ar_JO-clartts-medium', .9), ('en', EN, 'en_US-joe-medium', .88)):
        if lang not in langs: continue
        hear, low = listener(), []
        v = PiperVoice.load(f'{vd}/{vn}.onnx'); jobs = [(f'{k}{i}', t) for k, l in L.items() for i, t in enumerate(l)]
        for k, l in names.items():
            en = ENN[k].split(); assert len(en) == len(l), k; jobs += [('n:' + n, (VOW.get(n, n) if lang == 'ar' else en[i]) + '!') for i, n in enumerate(l)]
        jobs += [('t:' + i, (n if lang == 'ar' else ent[j]) + '.') for j, (i, n) in enumerate(teams)]
        idx, blob = {}, b''
        with tempfile.TemporaryDirectory() as d:
            for k, t in jobs:
                best = -1
                for q in range(1 if ':' in k else 4):
                    w = wave.open(d + '/t.wav', 'wb'); v.synthesize_wav(t, w, syn_config=SynthesisConfig(length_scale=sp * (1 + q * .04), noise_scale=.55 - q * .05, noise_w_scale=.4)); w.close(); r = 1 if ':' in k else hear(d + '/t.wav', t, lang)
                    if r > best: best = r; os.replace(d + '/t.wav', d + '/a.wav')
                    if r > .9: break
                if best < .8: low.append((k, round(best, 2)))
                if os.environ.get('KEEP'): os.makedirs(os.environ['KEEP'], exist_ok=True); subprocess.run(['cp', d + '/a.wav', f"{os.environ['KEEP']}/{lang}-{k.replace(':', '_')}.wav"], check=True)
                subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', d + '/a.wav', '-af', 'silenceremove=start_periods=1:start_threshold=-45dB,areverse,silenceremove=start_periods=1:start_threshold=-45dB,areverse,highpass=90,acompressor=threshold=-20dB:ratio=3:makeup=2,loudnorm=I=-17:TP=-1.5', '-ar', '22050', '-ac', '1', '-b:a', '24k', '-map_metadata', '-1', '-write_xing', '0', '-id3v2_version', '0', d + '/a.mp3'], check=True)
                b = open(d + '/a.mp3', 'rb').read(); idx[k] = [len(blob), len(b)]; blob += b
        j = json.dumps(idx, ensure_ascii=False, separators=(',', ':')).encode(); open(f'{out}/voice-{lang}.bin', 'wb').write(struct.pack('<I', len(j)) + j + blob); print(lang, len(jobs), 'مقطعاً', len(blob) // 1024, 'KB', 'أقل وضوحاً:', low, flush=True)
if __name__ == '__main__': main(*sys.argv[1:4])
