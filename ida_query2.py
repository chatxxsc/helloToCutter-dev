import requests, json, time, re

URL = 'http://127.0.0.1:10000/mcp/'
r = requests.get(URL, headers={'Accept': 'text/event-stream'}, timeout=30)
session_id = r.headers.get('mcp-session-id')

def call_tool(name, args=None):
    req = {'jsonrpc':'2.0','id':int(time.time()*1000),'method':'tools/call','params':{'name':name,'arguments':args or {}}}
    url = f'{URL}?session_id={session_id}'
    hdrs = {'Content-Type':'application/json','Accept':'application/json, text/event-stream','mcp-session-id':session_id}
    r2 = requests.post(url, json=req, headers=hdrs, timeout=120)
    for line in r2.text.split('\n'):
        if line.startswith('data:'):
            try: return json.loads(line[5:].strip())
            except: pass
    try: return r2.json()
    except: return {'raw': r2.text[:500]}

requests.post(f'{URL}?session_id={session_id}',
    json={'jsonrpc':'2.0','id':0,'method':'initialize','params':{'protocolVersion':'2024-11-05','capabilities':{},'clientInfo':{'name':'t','version':'1'}}},
    headers={'Content-Type':'application/json','Accept':'application/json, text/event-stream','mcp-session-id':session_id}, timeout=30)

# Get the full decompiled code for sub_4032C0 (which contains xrefs at 0x403521 and 0x4036FC)
# and sub_403770 (which contains xref at 0x403862)
# and sub_402B20 (which contains xref at 0x402B09)

res = call_tool('decompile', {'addr': 'sub_4032C0'})
content = res.get('result', {}).get('content', [])
for c in content:
    if c.get('type') == 'text':
        txt = c['text']
        lines = txt.split('\\n')
        for i, line in enumerate(lines):
            if '40F250' in line:
                start = max(0, i-2)
                end = min(len(lines), i+3)
                print(f'=== sub_4032C0 dword_40F250 usage ===')
                for j in range(start, end):
                    print(f'  {j}: {lines[j]}')
                
res2 = call_tool('decompile', {'addr': 'sub_403770'})
content2 = res2.get('result', {}).get('content', [])
for c in content2:
    if c.get('type') == 'text':
        txt = c['text']
        lines = txt.split('\\n')
        for i, line in enumerate(lines):
            if '40F250' in line:
                start = max(0, i-2)
                end = min(len(lines), i+3)
                print(f'=== sub_403770 dword_40F250 usage ===')
                for j in range(start, end):
                    print(f'  {j}: {lines[j]}')

# Also check what function is at 0x4036FC  
res3 = call_tool('list_functions', {'offset':0, 'count':200})
funcs = res3.get('result', {}).get('content', [{}])[0].get('text', '')
print(f'Functions check for 0x4036FC: {funcs[:500]}')
