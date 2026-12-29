// خادم «صافرة»: الحسابات، البحث عن خصم، الغرف الخاصة، الترتيب.   node server/football/index.js
const http = require('http'), fs = require('fs'), path = require('path'), crypto = require('crypto'), { WebSocketServer } = require('ws'), E = require('./engine'), { Room, cleanTac } = require('./room'), store = require('./store');
const MIME = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.jpg': 'image/jpeg', '.webp': 'image/webp', '.bin': 'application/octet-stream', '.txt': 'text/plain; charset=utf-8', '.mp3': 'audio/mpeg' };
const cleanName = s => { const n = String(s ?? '').normalize('NFC').replace(/[^\p{L}\p{M}\p{N} _.-]/gu, '').replace(/\s+/g, ' ').trim().slice(0, 16); return n.length >= 2 ? n : ''; };
async function start({ port = 0, db = store.open(), half = 120, away = 30, maxIp = 12, quiet = false } = {}) {
  await db.init(); const say = quiet ? () => { } : console.log, conns = new Map(), rooms = new Set(), codes = new Map(), ips = new Map(); let queue = [];
  const srv = http.createServer((q, r) => {
    const u = decodeURIComponent(new URL(q.url, 'http://x').pathname); if (u === '/health') { r.setHeader('content-type', 'application/json'); r.end(JSON.stringify({ ok: true, online: conns.size, rooms: rooms.size, v: E.NET_V })); return; }
    const f = path.normalize(path.join(E.DIR, u === '/' ? 'index.html' : u)); if (!f.startsWith(path.normalize(E.DIR)) || q.method !== 'GET') { r.statusCode = 404; r.end(); return; }
    fs.readFile(f, (e, b) => { if (e) { r.statusCode = 404; r.end(); return; } r.setHeader('content-type', MIME[path.extname(f)] || 'application/octet-stream'); r.setHeader('cache-control', 'no-cache'); r.end(b); });
  });
  const wss = new WebSocketServer({ server: srv, maxPayload: 65536, perMessageDeflate: false });
  const log = (c, k, i) => db.log(c.pid || null, k, i).catch(() => { }), info = async c => ({ t: 'me', id: c.pid, name: c.name, elo: c.elo, rank: await db.rank(c.pid), online: conns.size });
  const drop = c => { queue = queue.filter(q => q !== c); if (c.code) { codes.delete(c.code); c.code = null; } };
  const seat = c => ({ pid: c.pid, name: c.name, elo: c.elo, ...c.want, send: c.send });
  function open(a, b, ranked) {
    const R = new Room([seat(a), seat(b)], { half, away, ranked, done: async (R, r) => { rooms.delete(R); for (const x of R.s) { const c = conns.get(x.pid); if (c && c.room === R) { c.room = c.seat = null; if (r) { c.elo = x.side ? r.eb : r.ea; c.re = { pid: R.s[1 - x.side].pid, t: Date.now(), want: false }; } } } if (r) { try { await db.result(r); } catch (e) { console.error('result', e.message); } for (const x of R.s) { const c = conns.get(x.pid); if (c) c.send(await info(c)); } } } });
    rooms.add(R); [a, b].forEach((c, i) => { c.room = R; c.seat = R.s[i]; R.s[i].rtt = c.rtt; }); say(`غرفة ${R.id}: ${a.name} ضد ${b.name}`);
  }
  /* مباراة أخرى مع الخصم نفسه: تبدأ حين يوافق الاثنان خلال دقيقة، وهي ودية حتى لا تُجمع بها نقاط */
  const unre = c => { const o = c.re && conns.get(c.re.pid); c.re = null; if (o && o.re && o.re.pid === c.pid) { o.re = null; o.send({ t: 're', s: 'gone' }); } };
  /* البحث: نبدأ بمستوى قريب، ويتسع الفارق المسموح كل ثانية */
  function match() { const now = Date.now(); queue.sort((a, b) => a.elo - b.elo); for (let i = 0; i + 1 < queue.length; i++) { const a = queue[i], b = queue[i + 1], w = 80 + Math.max(now - a.since, now - b.since) / 1000 * 25; if (b.elo - a.elo <= w) { queue.splice(i, 2); open(a, b, true); i--; } } }
  const setWant = (c, d) => { const o = d.want || {}; c.want = { team: Number.isInteger(o.team) && E.TEAMS[o.team] ? o.team : 0, form: Object.hasOwn(E.FORMS, o.form) ? o.form : '4-3-3', tac: cleanTac(o.tac), assist: [0, 1, 2].includes(o.assist) ? o.assist : 1, asw: ['on', 'half', 'off'].includes(o.asw) ? o.asw : '' }; };
  const ACT = {
    async hi(c, d) {
      if (c.pid) return; if (d.v !== E.NET_V) { c.send({ t: 'err', e: 'version' }); return; } if (typeof d.key !== 'string' || !/^[0-9a-f]{48,128}$/.test(d.key)) { c.send({ t: 'err', e: 'key' }); return; }
      let p = null; if (typeof d.id === 'string' && /^[0-9a-f-]{36}$/.test(d.id)) p = await db.login(d.id, d.key); if (!p && d.id) { c.send({ t: 'err', e: 'login' }); return; } if (!p) p = await db.create(cleanName(d.name) || 'لاعب ' + crypto.randomInt(1000, 9999), d.key); if (p.banned) { c.send({ t: 'err', e: 'banned' }); c.ws.close(); return; }
      const old = conns.get(p.id); Object.assign(c, { pid: p.id, name: p.name, elo: p.elo }); conns.set(p.id, c); if (old) { c.room = old.room; c.seat = old.seat; old.room = old.seat = null; drop(old); old.pid = null; old.send({ t: 'err', e: 'elsewhere' }); old.ws.close(); }
      if (!c.room) for (const R of rooms) { const s = R.s.find(x => x.pid === p.id); if (s && !R.over) { c.room = R; c.seat = s; } } if (c.seat) c.want = { team: c.seat.team, form: c.seat.form, tac: c.seat.tac, assist: c.seat.assist, asw: c.seat.asw }; c.send(await info(c)); if (c.room) { c.seat.rtt = c.rtt; c.room.back(c.seat, c.send); }
    },
    async name(c, d) { const n = cleanName(d.name); if (!n) { c.send({ t: 'err', e: 'name' }); return; } c.name = n; await db.rename(c.pid, n); c.send(await info(c)); },
    re(c) { if (c.room || !c.re) { c.send({ t: 're', s: 'gone' }); return; } const o = conns.get(c.re.pid); if (!o || o.room || !o.re || o.re.pid !== c.pid || Date.now() - c.re.t > 60000) { c.re = null; c.send({ t: 're', s: 'gone' }); return; } c.re.want = true; if (!o.re.want) { c.send({ t: 're', s: 'wait' }); o.send({ t: 're', s: 'ask' }); return; } c.re = o.re = null; drop(c); drop(o); open(o, c, false); },
    find(c, d) { if (c.room) return; unre(c); drop(c); setWant(c, d); c.since = Date.now(); queue.push(c); c.send({ t: 'wait', n: queue.length }); match(); },
    room(c, d) { if (c.room) return; unre(c); drop(c); setWant(c, d); let k; do k = String(crypto.randomInt(10000, 100000)); while (codes.has(k)); codes.set(k, c); c.code = k; c.send({ t: 'code', code: k }); },
    join(c, d) { if (c.room) return; const h = codes.get(String(d.code)); if (++c.tries > 20) { c.ws.close(); return; } if (!h || h === c) { c.send({ t: 'err', e: 'code' }); return; } unre(c); unre(h); drop(c); drop(h); setWant(c, d); open(h, c, false); },
    cancel(c) { unre(c); drop(c); }, quit(c) { if (c.room) c.room.forfeit(c.seat, 'quit'); }, c(c, d) { if (c.room) c.room.cmd(c.seat, d); },
    async top(c) { c.send({ t: 'top', list: (await db.top(50)).map(p => ({ name: p.name, elo: p.elo, w: p.w, d: p.d, l: p.l, me: p.id === c.pid })), rank: await db.rank(c.pid) }); },
    async save(c, d) { if (!d.club || typeof d.club !== 'object' || JSON.stringify(d.club).length > 60000) return; await db.saveClub(c.pid, d.club); c.send({ t: 'saved' }); }, async load(c) { c.send({ t: 'club', club: await db.loadClub(c.pid) }); },
    pong(c, d) { if (c.pingAt && d.n === c.pingN) { const r = Math.min(1, (Date.now() - c.pingAt) / 1000); c.rtt = c.rtt * .7 + r * .3; c.pingAt = 0; if (c.seat) c.seat.rtt = c.rtt; } },
  }, BUSY = new Set(['hi', 'name', 'top', 'save', 'load']);
  wss.on('connection', (ws, q) => {
    const ip = String(q.headers['x-forwarded-for'] || q.socket.remoteAddress).split(',')[0].trim(); ips.set(ip, (ips.get(ip) || 0) + 1); if (ips.get(ip) > maxIp) { ws.close(1013); }
    const c = { ws, pid: null, room: null, seat: null, rtt: .1, tries: 0, bud: 160, budT: Date.now(), code: null, alive: true, pingN: 0, chain: Promise.resolve() }; c.send = o => { if (ws.readyState !== 1 || ws.bufferedAmount > 300000) return; ws.send(o instanceof ArrayBuffer || ArrayBuffer.isView(o) || Object.prototype.toString.call(o) === '[object ArrayBuffer]' ? Buffer.from(o) : JSON.stringify(o)); };
    ws.on('message', (data, bin) => {
      if (c.dead) return; const now = Date.now(); c.alive = true; c.bud = Math.min(160, c.bud + (now - c.budT) * .09); c.budT = now; if (--c.bud < 0) { c.dead = true; log(c, 'flood'); ws.close(1008); return; } /* أكثر من 90 رسالة في الثانية باستمرار */
      if (bin) { if (c.room && data[0] === 2) { const L = E.decInputs(new DataView(data.buffer, data.byteOffset, data.byteLength)); if (L) c.room.inputs(c.seat, L); else log(c, 'badinput'); } return; }
      let d; try { d = JSON.parse(data); } catch { return; } if (!d || typeof d.t !== 'string' || !Object.hasOwn(ACT, d.t) || !c.pid && d.t !== 'hi' && d.t !== 'pong') return;
      if (BUSY.has(d.t)) c.chain = c.chain.then(() => ACT[d.t](c, d)).catch(e => { console.error(d.t, e.message); c.send({ t: 'err', e: 'server' }); }); else try { ACT[d.t](c, d); } catch (e) { console.error(d.t, e.message); c.send({ t: 'err', e: 'server' }); } /* خطأ في طلب واحد لا يُسقط الخادم وكل مبارياته */
    });
    ws.on('close', () => { const n = ips.get(ip) - 1; n ? ips.set(ip, n) : ips.delete(ip); drop(c); unre(c); if (c.pid && conns.get(c.pid) === c) conns.delete(c.pid); if (c.room) c.room.leave(c.seat); }); ws.on('error', () => { });
  });
  let last = process.hrtime.bigint(); const loop = setInterval(() => { const n = process.hrtime.bigint(), dt = Number(n - last) / 1e9; last = n; for (const R of rooms) try { R.tick(dt); } catch (e) { console.error('غرفة', R.id, e); R.finish('void'); } }, 8);
  const slow = setInterval(() => { match(); for (const c of new Set([...conns.values()])) { if (!c.alive) { c.ws.terminate(); continue; } if (!c.pingAt || Date.now() - c.pingAt > 6000) { if (c.pingAt) c.alive = false; c.pingAt = Date.now(); c.pingN++; c.send({ t: 'ping', n: c.pingN, rtt: Math.round(c.rtt * 1000) }); } } }, 1000);
  await new Promise(r => srv.listen(port, r)); say('يعمل على المنفذ', srv.address().port); return { port: srv.address().port, rooms, conns, db, async stop() { clearInterval(loop); clearInterval(slow); for (const w of wss.clients) w.terminate(); wss.close(); await new Promise(r => srv.close(r)); await db.close(); } };
}
module.exports = { start, cleanName }; if (require.main === module) { start({ port: +process.env.PORT || 8090 }).then(s => { const end = () => s.stop().then(() => process.exit(0)); process.on('SIGTERM', end); process.on('SIGINT', end); }); }
