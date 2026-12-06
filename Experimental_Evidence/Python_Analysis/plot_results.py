import re, numpy as np, matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
U=ROOT/'Raw_Logs'; T=ROOT/'Performance_Graphs'
T.mkdir(exist_ok=True)
def read(f):
 return np.array([list(map(int,m.group(1).split(','))) for l in open(U/f) if (m:=re.search(r'RX\s+(-?\d+(?:,-?\d+){5,6})\s*$',l))])
b=read('PI_Master_Test_Log_Full.txt'); m=read('PI_Slave_Test_Log_Full.txt'); p=read('P_Only_Master_Log.txt'); n=read('PI_NoLoad_Master_Log.txt'); t=read('PI_Trial02_Slave.txt')
plt.rcParams.update({'font.size':10,'axes.spines.top':False,'axes.spines.right':False,'figure.dpi':160})
def plot(name,fn):
 fig,ax=plt.subplots(figsize=(8,3.1));fn(ax);ax.grid(alpha=.2);fig.tight_layout();fig.savefig(T/(name+'.png'));plt.close(fig)
def step(ax):
 for a,label in [(m,'PI 0.75 / 4'),(t,'PI 1.5 / 8')]:
  q=a[(a[:,0]>=2028)&(a[:,0]<12000)];ax.plot((q[:,0]-2028)/1000,q[:,5],label=label)
 ax.axhline(150,color='black',ls='--');ax.axhspan(142.5,157.5,alpha=.12,color='green');ax.set(xlabel='Seconds after command',ylabel='Speed (RPM)');ax.legend()
plot('step',step)
def compare(ax):
 for a,label in [(b,'PI, 50% load'),(p,'P-only, 50% load'),(n,'PI, 1% load')]:
  q=a[(a[:,0]>=2000)&(a[:,0]<12000)];ax.plot(q[:,0]/1000,q[:,2],label=label)
 ax.axhline(150,color='black',ls='--');ax.set(xlabel='Simulation time (s)',ylabel='Speed (RPM)');ax.legend()
plot('compare',compare)
def tracking(ax):
 q=b[b[:,0]<33000];ax.step(q[:,0]/1000,q[:,1],label='SP',where='post');ax.plot(q[:,0]/1000,q[:,2],label='PV');ax.set(xlabel='Simulation time (s)',ylabel='Speed (RPM)');ax.legend()
plot('tracking',tracking)
def fault(ax):
 q=m[(m[:,0]>=39000)&(m[:,0]<62000)];ax.plot(q[:,0]/1000,q[:,6],label='PWM');ax.step(q[:,0]/1000,((q[:,4]&2)>0)*255,label='Fault (scaled to 255)',where='post');ax.set(xlabel='Simulation time (s)',ylabel='PWM / fault');ax.legend()
plot('fault',fault)
def openloop(ax):
 ax.plot([20,40,60,80,100],[3,12,27,96,165],'o-',label='Encoder');ax.plot([20,40,60,80,100],[3.14,11.5,25.5,96.5,166],'x--',label='Motor model');ax.set(xlabel='PWM duty (%)',ylabel='RPM');ax.legend()
plot('open',openloop)
def load(ax):
 for a,label in [(b,'50% load'),(n,'1% load')]:
  q=a[(a[:,0]>=2000)&(a[:,0]<12000)];ax.plot(q[:,0]/1000,q[:,3],label=label)
 ax.set(xlabel='Simulation time (s)',ylabel='PWM (0–255)');ax.legend()
plot('load',load)
