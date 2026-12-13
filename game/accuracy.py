import csv,sys
def rows(p):
 with open(p,encoding='utf-8-sig') as f:
  return {tuple(row[:2]):list(map(float,row[2:5])) for row in csv.reader(f) if row[0]!='游戏起点'}
sim=rows(sys.argv[1])
ref=rows('../全域资料库/连通核验/两点测距.csv')
assert sim.keys()==ref.keys() and len(ref)==406
for i,k in enumerate(['直线','沿路','推定']):
 delta=sorted([(abs(v[i]-ref[key][i]),key) for key,v in sim.items()])
 print(k,'最大差异',delta[-1])
 assert delta[-1][0]<1
