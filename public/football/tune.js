/* كل أرقام الكاميرا والتحكم والمساعدة في مكان واحد. غيّر رقماً هنا فيتغير في اللعبة والخادم معاً.
   المسافات بالمتر، والزوايا بالدرجات، والأزمنة بالثواني. */
const TUNE = {
  sim: { step: 1 / 60, max: 4 }, /* خطوة الفيزياء ثابتة، والرسم يُنعَّم بين خطوتين */
  cam: {
    /* view: side من جانب الملعب، goal خلف الهجوم. h الارتفاع، d البعد، a ميل الكاميرا نحو المرمى، fov زاوية العدسة، zoom التكبير،
       follow سرعة التتبع، smooth النعومة. box كم تقترب عند منطقة الجزاء، spread كم تبتعد عند انتشار اللعب، pan دوران الكاميرا في مكانها، track تتبع العرض */
    presets: {
      wide: { n: 'ديناميكية واسعة', view: 'side', h: 15.5, d: 31, a: 7, fov: 31, zoom: 1, follow: 6, smooth: .35, box: .2, spread: 1, pan: 0, track: .82 },
      zoom: { n: 'ديناميكية قريبة', view: 'side', h: 11.5, d: 25.5, a: 15, fov: 32, zoom: 1, follow: 6.5, smooth: .35, box: .26, spread: .75, pan: 0, track: .88 },
      stadium: { n: 'الملعب', view: 'side', h: 25, d: 46, a: 0, fov: 30, zoom: 1, follow: 5, smooth: .5, box: .1, spread: .35, pan: 0, track: .64 },
      broadcast: { n: 'البث التلفزيوني', view: 'side', h: 19, d: 41, a: 0, fov: 26, zoom: 1, follow: 5.5, smooth: .45, box: .3, spread: .7, pan: .62, track: .55 },
      vertical: { n: 'عمودية', view: 'goal', h: 13, d: 18, a: 0, fov: 42, zoom: 1, follow: 6, smooth: .3, box: .12, spread: .6, pan: 0, track: .76 },
    },
    /* حدود أشرطة الكاميرا المخصصة: [أقل، أكثر، خطوة، الاسم] */
    sliders: { h: [6, 30, .5, 'الارتفاع'], d: [14, 52, 1, 'البعد'], a: [0, 25, 1, 'الزاوية'], fov: [22, 55, 1, 'مجال الرؤية'], zoom: [.7, 1.6, .05, 'التكبير'], follow: [2, 12, .5, 'سرعة التتبع'], smooth: [0, 1, .05, 'النعومة'] },
    portrait: { h: 1.5, d: 1.2, fov: 1.34, track: .94 }, /* الهاتف بالطول: عمودية دائماً، أعلى وأوسع */
    lead: 4.5, ballLead: .28, toward: .5, rush: 1.6, /* rush: بدأ اللعب والكاميرا لم تصل بعد؟ تسرع */ seen: .74, crowd: 7, zoomOut: .75, zoomIn: 1.25, maxOut: 1.32, boxFrom: 20, boxFull: 40, tilt: .145, lift: 3.5,
    swoop: 27, /* أقصى سرعة متوسطة للانتقال بين لقطتين */
    blend: { goalA: 1.4, goalB: 1.3, card: .8, play: .9, kick: 0, end: 0, pen: .8 }, /* مدة الانتقال الناعم إلى كل لقطة */
  },
  cine: { intro: 8.2, kick: .9, kickRise: 2, goalB: 2.75, end: 7.6, shake: 3.4, sub: 2.9, repFrom: 135, repSlow: 58, repSpeed: .95, repSlowSpeed: .45 },
  stick: { R: [66, 52, 40], dead: .1, curve: 1.2, smooth: [.07, .045, .025] }, /* نصف قطر العصا بالبكسل، والمنطقة الميتة، وتنعيم الاتجاه حسب الحساسية */
  pad: { dbl: .35, drag: 26, far: 74, tap: .16, keys: .2 }, /* لمستان للانطلاقة. drag سحب الإصبع عن الزر لاختيار نوع اللعبة، وfar سحبة طويلة. keys: زمن تدرّج عصا لوحة المفاتيح */
  charge: { shoot: [.12, .95], pass: [0, .7] },
  /* مستويات المساعدة. cone نصف زاوية البحث عن زميل، err مضاعف الخطأ، auto بعد كم ثانية يتبدل اللاعب وحده (0 يدوي)، press ضغط تلقائي عند ترك العصا */
  assist: [
    { n: 'كاملة', cone: 1.2, passErr: .45, shotErr: .7, lane: 8.5, powMix: 0, auto: .7, gap: 1.5, press: 2, corner: true },
    { n: 'متوسطة', cone: 1.0, passErr: .8, shotErr: .95, lane: 6, powMix: .45, auto: 1.1, gap: 2.5, press: 1, corner: false },
    { n: 'يدوي', cone: .3, passErr: 1, shotErr: 1.1, lane: 0, powMix: 1, auto: 0, gap: 0, press: 0, corner: false },
  ],
  dash: { t: .5, v: 1.17, acc: 1.5, cd: 1.35, stam: .035, min: .3, loose: 1.35 },
  tackle: { t: .16, reach: 1.45, miss: .42, cd: .7, far: 3.4, foul: .3 },
  jockey: { gap: 2.3, v: .74, near: 10, cut: 1.35 }, /* التراجع: مسافة الاحتواء، والسرعة، ومدى قطع التمريرة */
  shots: { power: { v: 1.13, err: 1.3, wind: .1 }, curve: { v: .9, side: 92, err: .95 }, chip: { v: .62, err: 1 }, low: { v: 1.03, err: .92 } },
  /* ركلة الترجيح: مضاعف السرعة والخطأ لكل نوع */
  pen: { power: { v: 1.12, err: 1.35 }, low: { v: .97, err: .8 }, chip: { v: 1, err: .8 } },
  /* الركض: من الهرولة jog إلى أقصى سرعة خلال up ثانية ما دمت ضاغطاً، ويهدأ خلال down بعد أن ترفع إصبعك */
  sprint: { jog: 5.3, up: .45, down: .6 },
  /* البينية: نقاط أمام الزميل وعلى جانبيه، ووزن: فارق الوصول قبل المدافع، وخلو خط التمرير، واتجاه العصا. slow وfast سرعة الكرة عند وصولها */
  through: { lead: [3, 5, 8, 11, 14, 18], wide: [-7, -3.5, 0, 3.5, 7], margin: 1.6, lane: 2.4, dir: 1.7, slow: 7, fast: 11, arr: 12 },
  /* القدم: turn من أي زاوية يغيّر القدم، near خصم يغلق جهة القدم القوية. الضعيفة أقل دقة وقوة */
  foot: { turn: .6, near: 1.7, err: 1.22, v: .95, pass: 1.15 }, passHard: 1.22,
  hand: .28, /* مدة تسليم الحركة من الذكاء إلى عصاك بعد التبديل */
};
const AST = k => TUNE.assist[k] || TUNE.assist[1];
if (typeof module !== 'undefined') module.exports = { TUNE };
