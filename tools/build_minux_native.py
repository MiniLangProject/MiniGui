"""Build the MiniGui native MinUX desktop bridge, without modifying MinUX."""
from pathlib import Path
import argparse
import shutil
import subprocess
from minux_font import generate

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--minux-root',type=Path,required=True)
    parser.add_argument('--output',type=Path,default=ROOT/'build/native/minux-x64')
    parser.add_argument('--font-dir',type=Path,
        default=Path('/usr/share/fonts/truetype/roboto/unhinted/RobotoTTF'))
    args=parser.parse_args()
    root, output=args.minux_root.resolve(),args.output.resolve()
    output.mkdir(parents=True,exist_ok=True)
    generate(args.font_dir, output)
    objects=[]
    for unit in ('minigui_minux','surface'):
        obj=output/(unit+'.o')
        objects.append(str(obj))
        subprocess.run(['g++','-std=c++17','-O2','-fPIC','-fno-exceptions','-fno-rtti',
        '-fno-stack-protector','-I'+str(output),'-I'+str(root/'include'),'-I'+str(root/'sdk/include'),
        '-c',str(ROOT/'native/minux'/(unit+'.cpp')),'-o',str(obj)],check=True)
    subprocess.run(['ld','-shared','--build-id=none','--hash-style=sysv','-z','max-page-size=4096',
        '-soname','libminigui_minux.so','-T',str(root/'user/shared_library.ld'),
        '-o',str(output/'libminigui_minux.so'),*objects,'-L'+str(root/'obj/user'),'-l:libc.so.1'],check=True)
    shutil.copyfile(root/'data/fonts/LICENSE-MinUX-Interface.txt', output/'LICENSE-MinUX-Interface.txt')
    print('MinUX MiniGui bridge built:',output/'libminigui_minux.so')


if __name__=='__main__':main()
