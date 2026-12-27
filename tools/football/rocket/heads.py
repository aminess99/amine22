# الرؤوس الاثنان والثلاثون: (ملف، مجموعة البشرة، خيارات)
# مزج: رأس جديد من شكل وخامة رأسين. extra: أجزاء شعر إضافية تبقى؛ وإلا حُذفت (قبعات ومعدات)
A,P='Adults/Male_Adult_','Professions/'
HEADS=[(A+'11','eu',{}),(A+'02','eu',{}),(A+'06','eu',{}),(A+'07','ar',{}),(A+'08','eu',{}),(A+'16','eu',{}),(P+'Sports_Male_01','eu',{}),(P+'Sports_Male_02','eu',{}),(P+'Sports_Male_04','eu',{}),(P+'Business_Male_04','eu',{}),
 (P+'Business_Male_06','ar',{}),(P+'Police_Male_04','eu',{}),(P+'Police_Male_07','ar',{}),(A+'09','as',dict(extra=1)),(A+'10','as',{}),(P+'Business_Male_02','as',{}),(A+'04','ar',{}),(A+'07','ar',dict(mix=(P+'Police_Male_01',.6,.5))),(P+'Sports_Male_03','la',dict(extra=1)),(P+'Business_Male_05','la',{}),
 (P+'Police_Male_01','ar',{}),(A+'12','af',{}),(P+'Military_Male_01','af',{}),(P+'Military_Male_06','af',{}),
 (A+'12','af',dict(mix=(P+'Sports_Male_03',.55,.3))),(P+'Military_Male_06','af',dict(mix=(P+'Business_Male_05',.5,.3))),(P+'Business_Male_02','as',dict(mix=(P+'Business_Male_06',.45,.25))),(P+'Business_Male_05','ar',dict(mix=(A+'02',.5,.35))),
 (A+'10','as',dict(mix=(P+'Business_Male_05',.5,.2))),(P+'Business_Male_02','as',dict(mix=(A+'10',.55,.4))),(P+'Military_Male_01','af',dict(mix=(P+'Sports_Male_02',.35,.12))),(A+'08','ar',dict(mix=(A+'04',.45,.3)))]
NX,NY,TW,TH=8,4,448,560        # بلاطات الأطلس
