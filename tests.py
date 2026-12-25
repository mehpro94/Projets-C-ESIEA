"""Contrôles des exemples du portfolio, avec Python standard uniquement."""
import math
import re
import subprocess
from pathlib import Path

paths = {'palindromes': 'Projet Semestre 1/Palindromes', 'automate': 'Projet Semestre 1/Automate cellulaire', 'vaisseaux': 'Projet Semestre 1/Vaisseaux', 'bigbinary': 'Projet Semestre 2/BigBinary', 'potoos': 'InterSemestriel/Potoos'}

def run(name, data='', expected=0):
    base, _, suffix = name.partition('/')
    name = str(Path(paths[base])/suffix)
    p = subprocess.run([f'./{name}/exemple'], input=data, timeout=15, capture_output=True, text=True)
    assert p.returncode == expected, (name,p.returncode,p.stderr)
    return p.stdout

def test():
    for upper, vals in [(1000000,[9009,828828,906609]), (100,[0,0,0])]:
        out = run('palindromes',f'{upper}\n')
        assert [int(x) for x in re.findall(r'est: (\d+)',out)] == vals
    assert run('automate','3 2 2\n0 1 0\n1 1 1\n0 1 0\n') == '010\n111\n010\n010\n101\n010\n'
    assert run('automate','1 0 2\n1\n') == '1\n0\n'
    assert run('potoos','4 3\n0 1 0\n0 0 1\n1 1 1\n0 1 1\n') == '1 0 3 2\n'
    run('potoos','1 1\n3\n',1)
    for level in ('niveau1','niveau2'):
        results = run('vaisseaux/'+level,'3 2 2\n0 0\n1 1\n1 1\n1 1\n')
        assert 'GAGNANT ALICE : 1 à 0' in results
        if level=='niveau2':
            assert results.startswith("Touché\nManqué\n")
        run('vaisseaux/'+level,'3 2 1\n0 0\n0 0\n',1)
    source = (Path(paths['bigbinary'])/'demo.c').read_text()
    n = {k:int(v,2) for k,v in re.findall(r'BigBinary (\w+) = creerBigBinaryDepuisChaine\("([01]+)"\)', source)}
    results = dict(re.findall(r'^([A-Z_0-9]+): (.*)$',run('bigbinary'),re.M))
    assert int(results['SOMME_1'],2)==n['A1']+n['B1']
    assert int(results['DIFF_2'],2)==n['A2']-n['B2']
    assert results['EQUAL_3']==str(n['A3']==n['B3']).lower()
    assert results['LESS_4']==str(n['A4']<n['B4']).lower()
    assert int(results['PGCD_1'],2)==math.gcd(n['PGCD_A'],n['PGCD_B'])
    assert int(results['MOD'],2)==n['MOD_A']%n['MOD_B']
    assert int(results['EXP_M'],2)==pow(n['EXP_A'],5,n['EXP_MOD'])
    print("Les six programmes ont passé les tests d’exemple.")

if __name__ == '__main__':
    test()
