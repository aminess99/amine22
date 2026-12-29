/* رياضيات العظام من human.js، وقراءة ملف الجسم */
const N = 23, NB = 21, RAD = Math.PI / 180;
/* ---------- رياضيات مصفوفات 3x3 مضغوطة ---------- */
const mul3 = (o, a, b) => { for (let r = 0; r < 3; r++) { const x = a[r * 3], y = a[r * 3 + 1], z = a[r * 3 + 2]; o[r * 3] = x * b[0] + y * b[3] + z * b[6]; o[r * 3 + 1] = x * b[1] + y * b[4] + z * b[7]; o[r * 3 + 2] = x * b[2] + y * b[5] + z * b[8]; } return o; };
const _x = new Float64Array(9), _y = new Float64Array(9), _z = new Float64Array(9), _t = new Float64Array(9), _l = new Float64Array(9);
const RX = a => { const c = Math.cos(a), s = Math.sin(a); _x[0] = 1; _x[1] = _x[2] = _x[3] = _x[6] = 0; _x[4] = c; _x[5] = -s; _x[7] = s; _x[8] = c; return _x; };
const RY = a => { const c = Math.cos(a), s = Math.sin(a); _y[4] = 1; _y[1] = _y[3] = _y[5] = _y[7] = 0; _y[0] = c; _y[2] = s; _y[6] = -s; _y[8] = c; return _y; };
const RZ = a => { const c = Math.cos(a), s = Math.sin(a); _z[8] = 1; _z[2] = _z[5] = _z[6] = _z[7] = 0; _z[0] = c; _z[1] = -s; _z[3] = s; _z[4] = c; return _z; };

/* ملف الجسم: الوصف JSON، ومعه الحركات */
const loadBody = (js, mvj, mv, moj, mo) => { const h = JSON.parse(js); h.moves = readMoves(mvj, mv); h.motion = null; const D = new MotionDB(moj, mo); if (D.ok) h.motion = D; return h; };
