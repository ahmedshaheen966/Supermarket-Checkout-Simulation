#!/usr/bin/env python3
"""Builds checkpoint2_team16.zip for CIE 205 Supermarket Rush (Checkpoint 2) and checks it first.

Usage (from any folder):
    python make_cp2_package.py --code <folder with .h/.cpp> --tests <folder with the 10 tests>
                               --doc <workload document .pdf/.docx> [--id ID.txt] [--team 16]

Test file naming (the script checks the pairs):   test01_input.txt  <->  test01_output.txt   ... test10
The zip contains:  ID.txt, code/, tests/, the workload document.  Executables and build folders are left out.
"""
import argparse, os, re, sys, zipfile

BAD_EXT = {'.exe', '.obj', '.pdb', '.ilk', '.idb', '.o', '.a', '.lib', '.dll', '.exp', '.ipch', '.sdf', '.suo', '.user'}
BAD_DIR = {'debug', 'release', 'x64', '.vs', 'cmakefiles', '__pycache__'}
CODE_EXT = {'.h', '.hpp', '.cpp', '.c', '.txt', '.md'}

def code_files(folder):
    out = []
    for root, dirs, files in os.walk(folder):
        dirs[:] = [d for d in dirs if d.lower() not in BAD_DIR]
        for f in files:
            if os.path.splitext(f)[1].lower() in CODE_EXT:
                out.append(os.path.join(root, f))
    return sorted(out)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--code', required=True); ap.add_argument('--tests', required=True)
    ap.add_argument('--doc', required=True);  ap.add_argument('--id', default='ID.txt')
    ap.add_argument('--team', default='16');  ap.add_argument('--out', default=None)
    a = ap.parse_args()
    problems, warnings = [], []

    if not os.path.isfile(a.id): problems.append('ID.txt not found: %s' % a.id)
    elif '<FILL IN' in open(a.id, encoding='utf-8', errors='ignore').read(): problems.append('ID.txt still has <FILL IN> placeholders')
    if not os.path.isfile(a.doc): problems.append('workload document not found: %s' % a.doc)
    elif os.path.splitext(a.doc)[1].lower() not in ('.pdf', '.docx'): warnings.append('workload document is not .pdf/.docx')

    code = code_files(a.code) if os.path.isdir(a.code) else []
    if not code: problems.append('no source files found in %s' % a.code)
    for f in code:
        if os.path.basename(f).lower() == 'cmugraphics.h' and 'testing_only' in f.replace('\\', '/'):
            problems.append('the TEST-ONLY mock CMU library is in the code folder: %s' % f)
    names = [os.path.basename(f) for f in code]
    if 'main.cpp' not in [n.lower() for n in names]: warnings.append('no main.cpp in the code folder')

    inputs, pairs = [], 0
    if os.path.isdir(a.tests):
        for f in sorted(os.listdir(a.tests)):
            m = re.fullmatch(r'(test\d+)_input\.txt', f)
            if m:
                inputs.append(f)
                if os.path.isfile(os.path.join(a.tests, m.group(1) + '_output.txt')): pairs += 1
                else: problems.append('missing output file for %s' % f)
    else:
        problems.append('tests folder not found: %s' % a.tests)
    if pairs < 10: problems.append('only %d test input/output pairs found, 10 are required' % pairs)

    for w in warnings: print('warning:', w)
    if problems:
        for p in problems: print('PROBLEM:', p)
        print('\nNo zip was made. Fix the problems above and run again.'); sys.exit(1)

    out = a.out or ('checkpoint2_team%s.zip' % a.team)
    with zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED) as z:
        z.write(a.id, 'ID.txt')
        z.write(a.doc, os.path.basename(a.doc))
        for f in code: z.write(f, 'code/' + os.path.relpath(f, a.code).replace('\\', '/'))
        for f in sorted(os.listdir(a.tests)):
            if re.fullmatch(r'test\d+_(input|output)\.txt', f): z.write(os.path.join(a.tests, f), 'tests/' + f)
    print('Made %s: %d code files, %d test pairs, workload document, ID.txt' % (out, len(code), pairs))

if __name__ == '__main__': main()
