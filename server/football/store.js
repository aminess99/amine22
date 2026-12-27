// التخزين: PostgreSQL إذا وُجد DATABASE_URL، وإلا ملف JSON للتجربة المحلية فقط.
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const sha = s => crypto.createHash('sha256').update(String(s)).digest('hex'), same = (a, b) => a.length === b.length && crypto.timingSafeEqual(Buffer.from(a), Buffer.from(b));
const pub = p => ({ id: p.id, name: p.name, elo: p.elo, w: p.w, d: p.d, l: p.l, gf: p.gf, ga: p.ga });
class FileStore {
  constructor(file) { this.f = file; this.d = { p: {}, m: [], g: [] }; if (file && fs.existsSync(file)) this.d = JSON.parse(fs.readFileSync(file, 'utf8')); }
  async init() { } async close() { this.write(); }
  write() { clearTimeout(this.t); this.t = null; if (this.f) { fs.writeFileSync(this.f + '.tmp', JSON.stringify(this.d)); fs.renameSync(this.f + '.tmp', this.f); } }
  dirty() { if (!this.t) { this.t = setTimeout(() => this.write(), 500); this.t.unref(); } }
  async create(name, key) { const id = crypto.randomUUID(); this.d.p[id] = { id, key: sha(key), name, elo: 1000, w: 0, d: 0, l: 0, gf: 0, ga: 0, club: null, banned: false }; this.dirty(); return pub(this.d.p[id]); }
  async login(id, key) { const p = this.d.p[id]; return p && same(p.key, sha(key)) ? { ...pub(p), banned: p.banned } : null; }
  async rename(id, name) { this.d.p[id].name = name; this.dirty(); }
  async saveClub(id, c) { this.d.p[id].club = c; this.dirty(); } async loadClub(id) { return this.d.p[id].club; }
  async result(r) { for (const [k, x, y, e] of [['a', r.sa, r.sb, r.ea], ['b', r.sb, r.sa, r.eb]]) { const p = this.d.p[r[k]]; if (!p) continue; p.gf += x; p.ga += y; p[r.win === k ? 'w' : r.win ? 'l' : 'd']++; if (r.ranked) p.elo = e; } this.d.m.push({ ...r, at: Date.now() }); this.dirty(); }
  async top(n) { return Object.values(this.d.p).filter(p => p.w + p.d + p.l > 0 && !p.banned).sort((a, b) => b.elo - a.elo).slice(0, n).map(pub); }
  async rank(id) { const p = this.d.p[id]; return p.w + p.d + p.l ? 1 + Object.values(this.d.p).filter(q => q.w + q.d + q.l > 0 && !q.banned && q.elo > p.elo).length : 0; }
  async log(player, kind, info) { this.d.g.push({ player, kind, info, at: Date.now() }); if (this.d.g.length > 5000) this.d.g.shift(); this.dirty(); }
}
class PgStore {
  constructor(url) { const { Pool } = require('pg'); this.q = new Pool({ connectionString: url, max: 8, ssl: /sslmode=require/.test(url) ? { rejectUnauthorized: true } : undefined }); this.q.on('error', e => console.error('db', e.message)); }
  async init() { await this.q.query(fs.readFileSync(path.join(__dirname, 'schema.sql'), 'utf8')); } async close() { await this.q.end(); }
  async one(s, a) { return (await this.q.query(s, a)).rows[0]; }
  async create(name, key) { return pub(await this.one('insert into players(id,key_hash,name) values($1,$2,$3) returning *', [crypto.randomUUID(), sha(key), name])); }
  async login(id, key) { const p = await this.one('update players set seen=now() where id=$1 and key_hash=$2 returning *', [id, sha(key)]); return p ? { ...pub(p), banned: p.banned } : null; }
  async rename(id, name) { await this.q.query('update players set name=$2 where id=$1', [id, name]); }
  async saveClub(id, c) { await this.q.query('update players set club=$2 where id=$1', [id, JSON.stringify(c)]); } async loadClub(id) { return (await this.one('select club from players where id=$1', [id]))?.club || null; }
  /* النتيجة والتقييمان في عملية واحدة: إما كلها أو لا شيء */
  async result(r) {
    const c = await this.q.connect(); try {
      await c.query('begin'); for (const [k, x, y, e] of [['a', r.sa, r.sb, r.ea], ['b', r.sb, r.sa, r.eb]]) { const f = r.win === k ? 'w' : r.win ? 'l' : 'd'; await c.query(`update players set gf=gf+$2, ga=ga+$3, ${f}=${f}+1, elo=case when $4 then $5 else elo end where id=$1`, [r[k], x, y, r.ranked, e]); }
      await c.query('insert into matches(a,b,sa,sb,elo_a,elo_b,reason,secs,ranked) values($1,$2,$3,$4,$5,$6,$7,$8,$9)', [r.a, r.b, r.sa, r.sb, r.ea, r.eb, r.reason, r.secs, r.ranked]); await c.query('commit');
    } catch (e) { await c.query('rollback').catch(() => { }); throw e; } finally { c.release(); }
  }
  async top(n) { return (await this.q.query('select * from players where w+d+l>0 and not banned order by elo desc limit $1', [n])).rows.map(pub); }
  async rank(id) { const p = await this.one('select elo, w+d+l as n from players where id=$1', [id]); return p && +p.n ? 1 + +(await this.one('select count(*) as c from players where w+d+l>0 and not banned and elo>$1', [p.elo])).c : 0; }
  async log(player, kind, info) { await this.q.query('insert into logs(player,kind,info) values($1,$2,$3)', [player, kind, info || null]); }
}
module.exports = { open: () => process.env.DATABASE_URL ? new PgStore(process.env.DATABASE_URL) : new FileStore(process.env.DATA_FILE || ''), FileStore, PgStore };
