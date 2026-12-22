import sys,types,tempfile,os
sys.path.insert(0,'release')
sys.modules['_Framework.ControlSurface']=types.SimpleNamespace(ControlSurface=type('Mock',(),{'update_display':lambda self:None}))
import ToneLensBridge as b
class Param:
    is_enabled=True
    automation_state=0
    min=0
    max=1
    value=0
    def __init__(self,name,items):
        self.name=name
        self.value_items=items
    def str_for_value(self,x):
        return self.value_items[round(x*(len(self.value_items)-1))]
def device():
    return types.SimpleNamespace(name='Waves Tune Real-Time',is_active=True,can_have_chains=False,parameters=[Param('Root Note',b.FLATS),Param('Scale',['Chromatic','Major','Natural Minor'])])
a,d=device(),device()
song=types.SimpleNamespace(tracks=[types.SimpleNamespace(devices=[a,d])],return_tracks=[],master_track=types.SimpleNamespace(devices=[]),begin_undo_step=lambda:None,end_undo_step=lambda:None)
bridge=b.ToneLensBridge.__new__(b.ToneLensBridge)
bridge.song=lambda:song
bridge.started=0
bridge.last=None
with tempfile.TemporaryDirectory() as tmp:
    for k in range(1,25):
        b.PATH=os.path.join(tmp,str(k))
        with open(b.PATH,'w') as f:f.write('888 '+str(k))
        bridge.update_display()
        assert open(b.PATH+'.ack').read().startswith('888 Aplicado')
        for dev in a,d:
            p,q=dev.parameters
            assert p.str_for_value(p.value)==b.FLATS[(k-1)%12]
            assert q.str_for_value(q.value)==('Major' if k<=12 else 'Natural Minor')
        bridge.last=None
d.parameters.pop()
try: b.apply(song,1)
except ValueError: pass
else: raise AssertionError()
assert a.parameters[0].value==1
print('24 keys x 2 devices + missing parameter OK')
