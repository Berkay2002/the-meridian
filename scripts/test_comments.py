import ast, io, re, tokenize, unittest
from pathlib import Path

ROOT=Path(__file__).absolute().parents[1]
FOLDERS=("src","camera","score","scripts")
SUFFIXES={".py",".h",".cpp",".cu",".cuh",".ps1",".sh",".cmd"}
C_TOKENS=re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|(//[^\n]*|/\*.*?\*/)',re.S)
SHELL_COMMENT=re.compile(r"<#.*?#>|(?:^|(?<=\s))#(?!!)[^\n]*",re.S|re.M)
BATCH_COMMENT=re.compile(r"^\s*@?(?:rem\b|::)[^\n]*",re.I|re.M)
ADVICE=("Delete the comment and fix what it explains: rename the value, split the function, or turn the claim into "
        "an assert or a check. A reason that code cannot hold goes in the commit message or the page AGENTS.md lists.")

def python_comments(text):
    found=[t.string for t in tokenize.generate_tokens(io.StringIO(text).readline)
           if t.type==tokenize.COMMENT and not t.string.startswith("#!")]
    for node in ast.walk(ast.parse(text)):
        if isinstance(node,(ast.Module,ast.ClassDef,ast.FunctionDef,ast.AsyncFunctionDef)):
            found.append(ast.get_docstring(node) or "")
    return [x for x in found if x]

def comment_lines(name,text):
    suffix=Path(name).suffix
    if suffix==".py":found=python_comments(text)
    elif suffix in (".h",".cpp",".cu",".cuh"):found=[m[1] for m in C_TOKENS.finditer(text) if m[1]]
    elif suffix in (".ps1",".sh"):found=SHELL_COMMENT.findall(text)
    else:found=BATCH_COMMENT.findall(text)
    return sum(x.strip().count("\n")+1 for x in found)

def survey(root=ROOT):
    for folder in FOLDERS:
        for path in sorted((root/folder).rglob("*")):
            if path.suffix in SUFFIXES and (n:=comment_lines(path.name,path.read_text(encoding="utf-8"))):
                yield f"{path.relative_to(root).as_posix()}: {n} comment lines"

class Comments(unittest.TestCase):
    def test_code_has_no_comments(self):
        found=list(survey())
        if found:self.fail("\n".join(["Comments found.",*found,ADVICE]))

    def test_comments_are_recognised(self):
        for name,text,lines in [
            ("a.h",'int a; // why\nconst char* u="http://x"; char c=\'"\';\n/* one\ntwo */',3),
            ("a.py",'"""Doc."""\nx="# text"\ny=1  # why\n',2),
            ("a.py",'#!/usr/bin/env python\nx=1\n',0),
            ("a.ps1","$a='b#c'\n# why\n",1),
            ("a.cmd","@echo off\nrem why\necho remark\n",1)]:
            self.assertEqual(comment_lines(name,text),lines,name)

if __name__=="__main__":unittest.main()
