#!/usr/bin/env python3
import sys
import json
import requests
import signal
import time

URL = "http://127.0.0.1:10000/mcp/"
session_id = None
initialized = False

def signal_handler(sig, frame):
    sys.stderr.write("\nShutting down bridge...\n")
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

def get_session_id():
    """从 IDA-MCP 获取 session ID"""
    global session_id
    try:
        response = requests.get(
            URL,
            headers={'Accept': 'text/event-stream'},
            timeout=30
        )
        # 从响应头获取 session ID
        session_id = response.headers.get('mcp-session-id')
        if session_id:
            sys.stderr.write(f"✓ Session ID: {session_id}\n")
            return True
        else:
            sys.stderr.write("No session ID in response headers\n")
            return False
    except Exception as e:
        sys.stderr.write(f"Session error: {e}\n")
        return False

def parse_sse_response(text, expected_id=None):
    """解析 SSE 格式的响应，返回匹配 expected_id 的 JSON-RPC 数据"""
    lines = text.split('\n')
    current_event = None
    candidates = []
    
    for line in lines:
        line = line.strip()
        if line.startswith('event:'):
            current_event = line[6:].strip()
        elif line.startswith('data:'):
            # 只解析 event: message 或没有 event 的 data
            if current_event is None or current_event == 'message':
                try:
                    data = json.loads(line[5:].strip())
                    # 确保是 JSON-RPC 格式
                    if isinstance(data, dict) and 'jsonrpc' in data:
                        candidates.append(data)
                except json.JSONDecodeError:
                    continue
    
    # 如果指定了 expected_id，优先返回匹配的响应
    if expected_id is not None:
        for data in candidates:
            if data.get('id') == expected_id:
                return data
    
    # 否则返回第一个有非 null id 的响应，或第一个响应
    for data in candidates:
        if 'id' in data and data['id'] is not None:
            return data
    
    return candidates[0] if candidates else None

def send_request(request):
    """发送请求到 IDA-MCP，始终返回标准 JSON-RPC 格式"""
    global initialized, session_id
    req_id = request.get('id')
    
    try:
        # 确保有 session ID
        if not session_id:
            if not get_session_id():
                return {
                    "jsonrpc": "2.0",
                    "id": req_id,
                    "error": {"code": -32000, "message": "Failed to get session ID"}
                }
        
        # 构建带 session_id 的 URL
        session_url = f"{URL}?session_id={session_id}"
        
        headers = {
            'Content-Type': 'application/json',
            'Accept': 'application/json, text/event-stream',
            'mcp-session-id': session_id
        }
        
        response = requests.post(
            session_url,
            json=request,
            headers=headers,
            timeout=30
        )
        
        # 处理 200 和 202 状态码
        if response.status_code in (200, 202):
            # 解析 SSE 响应
            data = parse_sse_response(response.text)
            if data:
                if request.get('method') == 'initialize' and 'result' in data:
                    initialized = True
                    sys.stderr.write("✓ Initialized\n")
                return data
            else:
                # 尝试直接解析 JSON
                try:
                    data = response.json()
                    if request.get('method') == 'initialize' and 'result' in data:
                        initialized = True
                        sys.stderr.write("✓ Initialized\n")
                    return data
                except:
                    # 返回文本作为 result
                    return {
                        "jsonrpc": "2.0",
                        "id": req_id,
                        "result": {"content": [{"type": "text", "text": response.text}]}
                    }
        else:
            error_msg = f"HTTP {response.status_code}: {response.text[:200]}"
            sys.stderr.write(f"Error: {error_msg}\n")
            return {
                "jsonrpc": "2.0",
                "id": req_id,
                "error": {"code": -32001, "message": error_msg}
            }
            
    except requests.exceptions.Timeout:
        sys.stderr.write("Request timeout\n")
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "error": {"code": -32002, "message": "Request timeout"}
        }
    except requests.exceptions.ConnectionError as e:
        sys.stderr.write(f"Connection error: {e}\n")
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "error": {"code": -32003, "message": f"Connection error: {e}"}
        }
    except Exception as e:
        sys.stderr.write(f"Unexpected error: {e}\n")
        return {
            "jsonrpc": "2.0",
            "id": req_id,
            "error": {"code": -32603, "message": str(e)}
        }

def main():
    global initialized, session_id
    
    sys.stderr.write("=" * 50 + "\n")
    sys.stderr.write("IDA MCP Bridge Started\n")
    sys.stderr.write(f"Endpoint: {URL}\n")
    sys.stderr.write("=" * 50 + "\n")
    sys.stderr.flush()
    
    # 获取初始 session ID
    get_session_id()
    
    last_heartbeat = time.time()
    
    for line in sys.stdin:
        try:
            if time.time() - last_heartbeat > 30:
                sys.stderr.write("Heartbeat\n")
                last_heartbeat = time.time()
            
            if not line.strip():
                continue
                
            request = json.loads(line)
            
            # 检查是否是请求（必须有 method 字段）
            if 'method' not in request:
                # 可能是响应或通知，直接透传
                sys.stderr.write(f"→ Pass-through (no method)\n")
                sys.stdout.write(line.strip() + "\n")
                sys.stdout.flush()
                continue
            
            method = request.get('method', 'unknown')
            req_id = request.get('id')
            
            sys.stderr.write(f"→ {method} (id={req_id})\n")
            
            # 处理初始化请求
            if method == 'initialize' and not initialized:
                request['params'] = {
                    "protocolVersion": "2024-11-05",
                    "capabilities": {},
                    "clientInfo": {
                        "name": "cline",
                        "version": "1.0.0"
                    }
                }
            
            response = send_request(request)
            
            # 确保响应是标准 JSON-RPC 格式
            if not isinstance(response, dict) or 'jsonrpc' not in response:
                # 如果返回的不是标准 JSON-RPC，包装成标准格式
                if isinstance(response, dict):
                    if 'result' in response:
                        response = {
                            "jsonrpc": "2.0",
                            "id": req_id,
                            "result": response['result']
                        }
                    elif 'error' in response:
                        err = response['error']
                        if isinstance(err, str):
                            err = {"code": -32603, "message": err}
                        elif not isinstance(err, dict):
                            err = {"code": -32603, "message": str(err)}
                        response = {
                            "jsonrpc": "2.0",
                            "id": req_id,
                            "error": err
                        }
                    else:
                        response = {
                            "jsonrpc": "2.0",
                            "id": req_id,
                            "result": response
                        }
                else:
                    response = {
                        "jsonrpc": "2.0",
                        "id": req_id,
                        "result": response
                    }
            
            # 确保 error 字段是对象格式
            if 'error' in response and isinstance(response['error'], str):
                response['error'] = {"code": -32603, "message": response['error']}
            
            # 确保 id 匹配（MCP 要求 id 必须是 string 或 number，不能是 null）
            if 'id' in response:
                if response['id'] is None and req_id is not None:
                    response['id'] = req_id
                elif response['id'] is None and req_id is None:
                    # 通知不需要响应
                    sys.stderr.write(f"← Notification response suppressed\n")
                    continue
            
            sys.stdout.write(json.dumps(response) + "\n")
            sys.stdout.flush()
            sys.stderr.write(f"← Response sent (id={response.get('id')})\n")
            
        except json.JSONDecodeError as e:
            sys.stderr.write(f"JSON decode error: {e}\n")
            # 无法解析请求，无法确定 id，发送 id=null 的错误响应
            # 但 MCP 客户端可能不接受 id=null，所以尝试省略 id
            error_response = {
                "jsonrpc": "2.0",
                "error": {"code": -32700, "message": f"Parse error: {e}"}
            }
            sys.stdout.write(json.dumps(error_response) + "\n")
            sys.stdout.flush()
        except Exception as e:
            sys.stderr.write(f"Loop error: {e}\n")
            error_response = {
                "jsonrpc": "2.0",
                "error": {"code": -32603, "message": str(e)}
            }
            sys.stdout.write(json.dumps(error_response) + "\n")
            sys.stdout.flush()

if __name__ == "__main__":
    main()