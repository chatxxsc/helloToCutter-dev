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

# Use py_eval to find what writes to 0x40F250
code = '''
import idc, idautils
addr = 0x40F250
results = []
# Search for instructions that reference this address
for head in idautils.Heads():
    if idc.is_code(idc.get_flags(head)):
        # Check if instruction references the address
        for i in range(4):
            op = idc.print_operand(head, i)
            if hex(addr) in op or str(addr) in op:
                mnem = idc.print_insn_mnem(head)
                func = idc.get_func_name(head)
                results.append(hex(head) + " " + mnem + " in " + func)
str(results)
'''

res = call_tool('py_eval', {'code': code})
content = res.get('result', {}).get('content', [])
for c in content:
    if c.get('type') == 'text':
        print(c['text'][:2000])
