-- قاعدة بيانات «صافرة». لا نخزن بريداً ولا كلمة سر: لكل جهاز مفتاح عشوائي، ونحفظ بصمته فقط.
create table if not exists players (
  id uuid primary key, key_hash text not null, name text not null, elo int not null default 1000,
  w int not null default 0, d int not null default 0, l int not null default 0, gf int not null default 0, ga int not null default 0,
  club jsonb, banned boolean not null default false, created timestamptz not null default now(), seen timestamptz not null default now()
);
create index if not exists players_rank on players (elo desc) where w + d + l > 0 and not banned;
create table if not exists matches (
  id bigserial primary key, a uuid references players(id) on delete set null, b uuid references players(id) on delete set null,
  sa int not null, sb int not null, elo_a int not null, elo_b int not null, reason text not null, secs int not null, ranked boolean not null, at timestamptz not null default now()
);
create index if not exists matches_a on matches (a, at desc);
create index if not exists matches_b on matches (b, at desc);
create table if not exists logs (id bigserial primary key, player uuid, kind text not null, info text, at timestamptz not null default now());
