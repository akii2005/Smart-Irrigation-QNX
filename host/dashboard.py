"""Host UDP dashboard: Python standard library only; no external AI or cloud calls."""
import socket,json,datetime,argparse
p=argparse.ArgumentParser();p.add_argument('--port',type=int,default=5005);p.add_argument('--log',default='dashboard.jsonl');a=p.parse_args()
s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);s.bind(('0.0.0.0',a.port));print(f'Listening UDP {a.port}; Ctrl+C to stop',flush=True)
with open(a.log,'a',encoding='utf-8') as f:
    while True:
        data,addr=s.recvfrom(4096)
        try:
            d=json.loads(data); m=int(d['moisture']);valid=int(d['valid']);pump=int(d['pump']);seq=int(d['seq'])
            if not valid: note='FAULT: inspect sensor; pump should be OFF'
            elif m<45: note='Dry: irrigation requested'
            elif m>=80: note='Wet: stop irrigation'
            else: note='Hysteresis band: retain pump state'
            print(f'#{seq:02} | moisture={m:3}% | temp={d["temperature"]} C | humidity={d["humidity"]}% | pump={"ON" if pump else "OFF"} | {note}',flush=True)
            f.write(json.dumps({'received':datetime.datetime.now().isoformat(),**d,'advice':note})+'\n');f.flush()
        except (ValueError,KeyError,TypeError) as e: print('Malformed packet:',e,flush=True)
