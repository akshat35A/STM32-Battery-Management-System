import argparse
import csv
import time
import serial

def parse(line):
    fields=line.strip().split(',')
    if len(fields)!=6: raise ValueError('invalid frame length')
    seq, ticks, mv, soc, state, dropped=fields
    row=(int(seq),int(ticks),int(mv),int(soc),state,int(dropped))
    if not 0<=row[3]<=100 or state not in {'STARTUP','NORMAL','LOW','HIGH','SENSOR_ERROR'}:
        raise ValueError('invalid frame')
    return row

def main():
    p=argparse.ArgumentParser()
    p.add_argument('port')
    p.add_argument('--output',default='telemetry.csv')
    args=p.parse_args()
    with serial.Serial(args.port,115200,timeout=1) as port,open(args.output,'w',newline='') as f:
        writer=csv.writer(f)
        writer.writerow(['host_epoch','sequence','tick_ms','voltage_mv','soc_estimate','status','dropped'])
        try:
            while True:
                data=port.readline()
                if not data: continue
                try: row=parse(data.decode('ascii'))
                except (ValueError,UnicodeError): continue
                writer.writerow((time.time(),*row));f.flush()
                print(f'{row[2]/1000:.3f} V | SOC~{row[3]}% | {row[4]} | drops={row[5]}')
        except KeyboardInterrupt: pass
if __name__=='__main__': main()
