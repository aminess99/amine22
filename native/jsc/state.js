/* حالة العرض المشتركة */
let m = null, rep = null, mode = 'demo', time = 0;
const linkView = () => { m = linkMatch(null); moodOf(m, m.pl[0], 0); feel(m.pl[0], 1, 1); const h = loadBody('', '', new Int16Array(1), '', new Int16Array(1)), A = new Animator(h), b = sim.view(false); sim.run(0, S => S > 0); A.ball = b; A.own = b.owner ? b.owner.id : -1; A.pose(0, sim.vw[0], 0, 1); };
