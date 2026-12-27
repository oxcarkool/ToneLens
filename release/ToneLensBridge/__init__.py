import os, time, re
from _Framework.ControlSurface import ControlSurface

PATH=os.path.expanduser('~/Library/Caches/ToneLens.request')
NOTES=('c','c#','d','d#','e','f','f#','g','g#','a','a#','b')
FLATS=('c','db','d','eb','e','f','gb','g','ab','a','bb','b')
def norm(s):
    return re.sub('[^a-z0-9#]','',str(s).lower().replace('♯','#').replace('♭','b'))

def walk(devices):
    for dev in devices:
        if dev.can_have_chains:
            for chain in dev.chains:
                yield from walk(chain.devices)
        elif norm(dev.name).startswith(('wavestunerealtime','tunerealtime','tlwaves')):
            yield dev

def label(p,v):
    try:
        try:
            items=p.value_items
            if len(items)>1 and p.max>p.min:
                return norm(items[round((v-p.min)*(len(items)-1)/(p.max-p.min))])
        except Exception:
            pass
        return norm(p.str_for_value(v))
    except Exception:
        return ''

def locate(p,names):
    if not p.is_enabled or int(getattr(p,'automation_state',0))!=0:
        raise ValueError('Control bloqueado o automatizado')
    try:
        steps=len(p.value_items)-1
    except Exception:
        steps=0
    if steps<1 or steps>512:
        steps=256
    vals=[p.min+(p.max-p.min)*i/steps for i in range(steps+1)]
    matches=[x for x in vals if label(p,x) in names]
    if not matches:
        raise ValueError('Live no muestra los nombres de nota o escala')
    return p,matches[len(matches)//2],names,p.value

def apply(song,k):
    if not 1<=k<=24:
        raise ValueError('Tonalidad no valida')
    i=(k-1)%12
    roots={NOTES[i],FLATS[i],NOTES[i]+FLATS[i],FLATS[i]+NOTES[i]}
    modes={'minor','naturalminor','minornatural','naturalmin','minnatural','min','aeolian'} if k>12 else {'major','maj','ionian'}
    plan=[]
    for tr in list(song.tracks)+list(song.return_tracks)+[song.master_track]:
        for dev in walk(tr.devices):
            if not dev.is_active:
                continue
            params={norm(getattr(p,'original_name',p.name)):p for p in dev.parameters}
            params.update({norm(p.name):p for p in dev.parameters})
            def get(names):
                for name in names:
                    if name in params:
                        return params[name]
                raise ValueError('Usa Configure para exponer Root y Scale')
            scale=get(('scale','scaletype','mode','scaleselect','scalename','scalechoice'))
            root=get(('root','rootnote','key','scaleroot','rootkey','keyroot','rootnoteselect'))
            plan.extend([locate(scale,modes),locate(root,roots)])
    if not plan:
        raise ValueError('No se encontro Waves Tune Real-Time activo')
    changed=[]
    song.begin_undo_step()
    try:
        for p,val,names,old in plan:
            changed.append((p,old))
            p.value=val
        if any(label(p,p.value) not in names for p,val,names,old in plan):
            raise ValueError('Live no confirmo los dos controles')
    except Exception:
        for p,old in changed:
            try: p.value=old
            except Exception: pass
        raise
    finally:
        song.end_undo_step()
    return 'Aplicado en Live: '+NOTES[i].upper()+(' menor' if k>12 else ' mayor')+'  /  '+str(len(plan)//2)+' instancia(s)'

class ToneLensBridge(ControlSurface):
    def __init__(self,c_instance):
        super().__init__(c_instance=c_instance)
        self.last=None
        self.started=time.time()
        self.pulse=0
        self.log_message("ToneLensBridge 0.2.0 loaded")
    def update_display(self):
        super().update_display()
        try:
            now=time.time()
            if now>=getattr(self,"pulse",0):
                with open(PATH+".live","w") as f: f.write("0.2.0")
                self.pulse=now+1
            t=os.path.getmtime(PATH)
            if t<self.started or t==self.last or time.time()-t>3:
                return
            with open(PATH) as f:
                nonce,key=f.read(100).split()
            self.last=t
            try:
                result=apply(self.song(),int(key))
            except ValueError as exc:
                result=str(exc)
            except Exception as exc:
                self.log_message('ToneLens: '+str(exc))
                result='Error de Live. Revisa Log.txt'
            with open(PATH+'.tmp','w') as f:
                f.write(nonce+' '+result)
            os.replace(PATH+'.tmp',PATH+'.ack')
        except (OSError,ValueError):
            pass

def create_instance(c_instance):
    return ToneLensBridge(c_instance)
