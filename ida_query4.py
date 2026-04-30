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

# Disasm around each xref to see the context
for addr in [0x402B09, 0x403521, 0x4036FC, 0x403862]:
    # Get 10 instructions around this address
    res = call_tool('linear_disasm', {'start_address': addr - 0x10, 'count': 16})
    content = res.get('result', {}).get('content', [])
    for c in content:
        if c.get('type') == 'text':
            txt = c['text']
            lines = txt.split('\\n')
            print(f'=== Disasm around 0x{addr:X} ===')
            for line in lines:
                print(f'  {line}')
            print()
