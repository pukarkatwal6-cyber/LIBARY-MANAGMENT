"""Optional integration test. Runs only on fresh temporary files."""
from pathlib import Path
import tempfile, subprocess, shutil, time, urllib.request, urllib.error, json, os
root=Path(__file__).resolve().parents[1]
url='http://127.0.0.1:8765'
def api(action=None,fail=False,**fields):
    body=json.dumps(dict(action=action,fields=fields)).encode() if action else None
    request=urllib.request.Request(url+'/api',body,{'Content-Type':'application/json','Origin':url})
    try:
        with urllib.request.urlopen(request,timeout=5) as res:
            assert not fail,action
            return json.load(res)
    except urllib.error.HTTPError as err:
        assert fail and err.code==400,err.read()
def start():
    proc=subprocess.Popen(['node','server.js'],stdout=subprocess.PIPE,text=True)
    assert 'Open http' in proc.stdout.readline(), 'Stop any server using port 8765'
    return proc
with tempfile.TemporaryDirectory() as tmp:
    os.chdir(tmp)
    shutil.copytree(root/'frontend','frontend')
    shutil.copy(root/'server.js','.')
    subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror',str(root/'backend/main.c'),'-o','libranova'],check=True)
    proc=start()
    try:
        assert api()['media']==[]
        item=dict(title='नेपाल & "C"',creator='Author',category='Books',type='Physical',year=2026,copies=2)
        for cat in ['Books','Movies','Songs','Games','Local Art']:
            api('add',**{**item,'category':cat,'type':'Digital' if cat=='Songs' else 'Physical'})
        assert len(api()['media'])==5
        for bad in [dict(title=' '),dict(copies=-1),dict(category='x'*40),dict(year=999)]:
            api('add',True,**{**item,**bad})
        api('member',name='Test',email='test@example.org')
        loan=dict(mediaId=1,memberId=1,days=14,mode='Physical loan')
        api('checkout',True,**{**loan,'memberId':99})
        api('checkout',True,**{**loan,'mediaId':3})
        api('checkout',**loan)
        api('checkout',**loan)
        api('checkout',True,**loan)
        api('remove',True,id=1)
        api('edit',True,id=1,**{**item,'copies':1})
        assert api('edit',id=1,**{**item,'copies':4})['media'][0]['available']==2
        api('close',id=1)
        api('close',True,id=1)
        assert api('close',id=2)['media'][0]['available']==4
        api('checkout',mediaId=3,memberId=1,days=1,mode='Digital access')
        assert api('close',id=3)['media'][2]['available']==2
        api('remove',id=5)
        proc.terminate(); proc.wait()
        proc=start()
        state=api()
        assert len(state['media'])==4 and state['media'][0]['title']==item['title']
        assert len(state['loans'])==3 and len(state['members'])==1
        print('API, validation, circulation and restart passed')
        subprocess.run(['node',str(root/'tests/ui.js')],check=True)
    finally:
        proc.terminate(); proc.wait()
        os.chdir(root)
