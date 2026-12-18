"""Read-only HS-02A image inspection. Python 3.8+, standard library."""
import argparse
import hashlib
import struct
from pathlib import Path

KNOWN = {
    'b212ce18974111abfd9cfed67adc6b0b95c98eab9d55e3c889a968598bc47543': '1.8',
    'b55bfb2dce6776fc0ca9d862250426d1daa26736d6c796b9b961ee5d9eee289f': '2.1.1',
    '11a72d1e713e1e54ba4dc0ad1e3e4755d929a14a029183a63a3682ba0fd656aa': '2.2.4',
    'f9a493f08f808e8eddc27af7ba5d5c6810edd48226b7eabb30371d12ef4e51bf': 'EXP1',
}
BASE = 0x08005800

def inspect(file):
    b = file.read_bytes()
    if len(b) < 24 or b[:4] != b'bin\0':
        raise ValueError('not an HS-02A application container')
    digest = hashlib.sha256(b).hexdigest()
    version = KNOWN.get(digest, 'unknown')
    length, = struct.unpack_from('<I', b, 4)
    sp, reset = struct.unpack_from('<II', b, 16)
    print(f'{file.name}: {version} SHA256={digest}')
    print(f'bytes={len(b)} field04={length} extra={len(b)-16-length} '
          f'MSP={sp:#010x} reset={reset:#010x}')
    if version == 'unknown':
        print('No model-specific offsets assumed for this hash.')
        return
    # Scan the scatter-load records instead of assuming .data ends at EOF.
    for i in range(16,len(b)-15,4):
        src,dst,size = struct.unpack_from('<III',b,i)
        if dst==0x20000000 and size in (88,104) and BASE<=src<BASE+len(b)-16:
            off=src-BASE+16
            print(f'.data file={off:#x}, size={size}, doubles at +24:',
                  struct.unpack_from('<ddd',b,off+24))
            break
    if version in ('2.2.4','EXP1'):
        def read(addr,n):
            j=addr-BASE+16
            return b[j:j+n]
        for addr in [0x0800745A,0x08007488]:
            op,=struct.unpack('<H',read(addr,2))
            delta,=struct.unpack('b',bytes([op & 255]))
            cond={0xd2:'BHS',0xd9:'BLS'}[op>>8]
            print(f'{addr:#010x}: {cond} {addr+4+2*delta:#010x}')
        for addr in (0x08007548,0x08007550,0x08007558,0x08007560):
            print(hex(addr),struct.unpack('<d',read(addr,8))[0])
        if version=='2.2.4':
            print('SHA256 after 228 zero bytes (in memory only):',
                  hashlib.sha256(b+bytes(228)).hexdigest())

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('files',nargs='+',type=Path)
    args=parser.parse_args()
    for file in args.files:
        try:
            inspect(file)
        except (OSError,ValueError) as error:
            parser.error(str(error))
