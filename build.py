# MIT License
#
# Copyright (c) 2026 shadowy-pycoder
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
from __future__ import annotations

import itertools
import re
import shutil
import subprocess
from io import TextIOWrapper
from pathlib import Path

INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"\n]+)"')
CWD = Path.cwd()
DIST = CWD / 'dist'
LICENSE = CWD / 'LICENSE'


def resolve_header(f: TextIOWrapper, header: Path, included: set[str] | None = None) -> None:
    if included is None:
        included = set()
    if header.name in included:
        return
    included.add(header.name)
    print(f'Resolving {header}')
    content = Path.read_text(header)
    for line in itertools.dropwhile(lambda x: x.startswith('//'), content.splitlines(keepends=True)):
        if matches := INCLUDE_RE.findall(line):
            for match in matches:
                match_cwd_path = CWD / match
                match_dist_path = DIST / match
                if header.name != 'sp.h' and Path.exists(match_dist_path):
                    print(f'Using {match_dist_path}')
                    dist_content = Path.read_text(match_dist_path)
                    f.writelines(
                        itertools.dropwhile(lambda x: x.startswith('//'), dist_content.splitlines(keepends=True))
                    )
                elif Path.exists(match_cwd_path):
                    resolve_header(f, match_cwd_path, included)
                else:
                    f.write(line)
        else:
            f.write(line)


def main() -> None:
    if Path.exists(DIST):
        shutil.rmtree(DIST)
    print(f'Creating {DIST}')
    Path.mkdir(DIST)
    licence_content = Path.read_text(LICENSE)
    licence_content = '\n'.join(f'// {line}' for line in licence_content.splitlines()) + '\n'
    version = subprocess.check_output(['git', 'describe', '--tags', '--dirty', '--always'], text=True)
    version = f'// version: {version.strip()}\n//\n'
    for header in Path.glob(CWD, '*.h'):
        new_header_path = DIST / header.name
        print(f'Generating {new_header_path}...')
        with Path.open(new_header_path, mode='a') as f:
            header_name = f'// file: {new_header_path.name}\n'
            f.write(header_name)
            f.write(version)
            f.write(licence_content)
            resolve_header(f, CWD / header)
        print(f'Generating {new_header_path}... Done.')


if __name__ == '__main__':
    main()
