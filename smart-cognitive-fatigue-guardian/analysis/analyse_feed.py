# Recomputes the Edge AI risk score for every sample in the ThingSpeak export
# and compares it with the state sent by Node 1.
# Usage: python3 analyse_feed.py ../data/thingspeak_feed_213_samples.csv
import pandas as pd, numpy as np, sys
d=pd.read_csv(sys.argv[1],parse_dates=['created_at'])
d=d.rename(columns={'field1':'T','field2':'H','field3':'L','field4':'S','field5':'state'})
def s_t(t): return 2 if (t>27 or t<17) else (1 if t>25 else 0)
def s_h(h): return 2 if (h>70 or h<30) else (1 if h>62 else 0)
def s_l(l): return 2 if l>=252 else (1 if l>=248 else 0)
def s_s(s): return 2 if s>600 else (1 if s>400 else 0)
d['st']=d['T'].map(s_t); d['sh']=d['H'].map(s_h); d['sl']=d['L'].map(s_l); d['ss']=d['S'].map(s_s)
d['R']=0.4*d.st+0.2*d.sh+0.25*d.sl+0.15*d.ss
d['pred']=np.where(d.R>=1.1,2,np.where(d.R>=0.5,1,0))
print('N',len(d)); print('agreement',(d.pred==d.state).mean(), d[d.pred!=d.state][['entry_id','T','H','L','S','state','R']])
d['day']=d.created_at.dt.date
for k,g in d.groupby('day'):
    print(k,len(g),g.created_at.min().time(),g.created_at.max().time())
print(d[['T','H','L','S','R']].describe().round(2))
print(d.state.value_counts(normalize=True).round(3), d.state.value_counts())
gaps=d.created_at.diff().dt.total_seconds()
print('median gap',gaps.median(), 'mean within session', gaps[gaps<60].mean().round(2))
s1=d[d.state==1]
def why(r):
    parts=[]
    if r.st: parts.append('T')
    if r.sh: parts.append('H')
    if r.sl: parts.append('L')
    return '+'.join(parts)
print(s1.apply(why,axis=1).value_counts())
print('max R',d.R.max(), d.loc[d.R.idxmax(),['entry_id','T','H','L','R']].to_dict())
print('time T>25 share',(d['T']>25).mean().round(3))
print(d[['T','H','L','S','R']].corrwith(d.state).round(2))
# transitions
print('transitions 0->1',((d.state.shift()==0)&(d.state==1)).sum(),'1->0',((d.state.shift()==1)&(d.state==0)).sum())
# episode lengths of state1
runs=(d.state!=d.state.shift()).cumsum(); ep=d[d.state==1].groupby(runs).size(); print('episodes',len(ep),'max len',ep.max(), ep.values)
print(d[d.entry_id.isin([13,22,49,64,113,114,173,182])][['entry_id','created_at','T','H','L','R','state']])
