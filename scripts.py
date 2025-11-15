import os
import sys
import glob 
import subprocess

args_len = len(sys.argv)
build_dir = 'build'

if args_len < 2: 
    raise SyntaxError('Usage: python scripts.py *name *..args')

name = sys.argv[1]

match name:
    case 'glob':
        sources = glob.glob('src/**/*.cpp', recursive=True)
        for path in sources:
            print(os.path.normpath(path))        
    case 'build':
        if not os.path.isdir(build_dir):
            subprocess.run(['meson', 'setup', build_dir], check=True)
        elif args_len >= 3 and sys.argv[2] == 'reconfigure':
            subprocess.run(['meson', 'setup', '--reconfigure', build_dir], check=True)

        subprocess.run(['meson', 'compile', '-C', build_dir], check=True)
    case _: 
        raise NameError('Unknown script name: ' + name)
