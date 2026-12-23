#!/usr/bin/env python3
"""Find code that only works by accident of the ARM register allocation.

The decompiled sources matched byte for byte, so some calls leave out arguments that happened to
be in the right register, use the result of a void function, or pass a struct where the callee
takes an integer. None of that survives a different CPU. Every call is compared, through casts,
with the definition of its callee.

    abi_check.py [PATH_PREFIX ...]     list problems whose call or callee file starts with a prefix
"""
import sys,os,glob,pickle,re,collections
from multiprocessing import Pool
try:
    import clang.cindex as ci
except ImportError:
    sys.exit('needs: pip install libclang')
from clang.cindex import CursorKind as K, TypeKind as T
ROOT=os.path.abspath(os.path.join(os.path.dirname(__file__),'..','..'))
def by_ref(t):
    """C++ classes with their own copy constructor or destructor are passed as a pointer and
    returned in memory, whatever their size."""
    d=t.get_declaration()
    for x in d.get_children():
        if x.kind==K.DESTRUCTOR or (x.kind==K.CONSTRUCTOR and x.is_copy_constructor()) or x.is_virtual_method(): return True
        if x.kind==K.CXX_BASE_SPECIFIER and by_ref(x.type.get_canonical()): return True
        if x.kind==K.FIELD_DECL:
            f=x.type.get_canonical()
            while f.kind==T.CONSTANTARRAY: f=f.element_type.get_canonical()
            if f.kind==T.RECORD and by_ref(f): return True
    return False
def cls(t,ret=False):
    t=t.get_canonical(); k=t.kind
    if k==T.VOID: return 'v'
    if k in(T.FLOAT,): return 'f'
    if k in(T.DOUBLE,T.LONGDOUBLE): return 'd'
    if k in(T.LONGLONG,T.ULONGLONG): return 'l'
    if k==T.RECORD: return ('M' if ret else 'i') if by_ref(t) else 'S%d'%t.get_size()
    return 'i'
def fn_type(c):
    """The function type a call is made through, casts included."""
    t=c.type.get_canonical()
    if t.kind in(T.POINTER,T.LVALUEREFERENCE): t=t.get_pointee().get_canonical()
    return t if t.kind in(T.FUNCTIONPROTO,T.FUNCTIONNOPROTO) else None
def key(d,f):
    n=d.mangled_name or d.spelling
    return f+':'+n if d.storage_class==ci.StorageClass.STATIC and d.kind==K.FUNCTION_DECL else n
def strip(c):
    while c.kind in(K.PAREN_EXPR,K.UNEXPOSED_EXPR,K.CSTYLE_CAST_EXPR,K.UNARY_OPERATOR,K.CXX_REINTERPRET_CAST_EXPR):
        ch=[x for x in c.get_children() if x.kind.is_expression()]
        if not ch: break
        c=ch[-1]
    return c
def job(f):
    ix=ci.Index.create(); cpp=f.endswith('.cpp') or '-lang c++' in open(f,encoding='latin-1').read(600)
    a=['-x','c++' if cpp else 'c','-std=gnu++98' if cpp else '-std=gnu99','-target','armv5te-none-eabi','-Iinclude','-Idreamcast/include','-DPLATFORM_DC','-include','dreamcast/include/dc_port.h','-Wno-everything','-Wreturn-type','-Wuninitialized','-Wsometimes-uninitialized','-fms-extensions','-ferror-limit=0','-Dasm=__asm__']
    tu=ix.parse(f,a); D={};C=[]
    err=[(d.location.line,d.option or 'error',str(d.spelling)[:140]) for d in tu.diagnostics if (d.severity>=3 and 'incompatible' not in d.spelling and 'undeclared function' not in d.spelling) or d.severity==2]
    def parent_used(p,c):
        return p is not None and p.kind not in(K.COMPOUND_STMT,K.IF_STMT,K.FOR_STMT,K.WHILE_STMT,K.DO_STMT,K.CASE_STMT,K.DEFAULT_STMT,K.LABEL_STMT,K.SWITCH_STMT) 
    def walk(c,fn,st):
        for x in c.get_children():
            if fn is None and (x.location.file is None or x.location.file.name.replace('./','')!=f) and x.kind in(K.FUNCTION_DECL,K.STRUCT_DECL,K.TYPEDEF_DECL,K.VAR_DECL,K.CLASS_DECL) and not (x.kind==K.FUNCTION_DECL and x.is_definition()): continue
            g=fn
            if x.kind in(K.FUNCTION_DECL,K.CXX_METHOD,K.CONSTRUCTOR,K.DESTRUCTOR) and x.is_definition():
                g=x.spelling
                if x.kind in(K.FUNCTION_DECL,K.CXX_METHOD):
                    ps=[cls(p.type) for p in x.get_arguments()]
                    # used parameters
                    used=set()
                    names={p.spelling:i for i,p in enumerate(x.get_arguments())}
                    for y in x.walk_preorder():
                        if y.kind==K.DECL_REF_EXPR and y.spelling in names: used.add(names[y.spelling])
                    if x.kind==K.CXX_METHOD and not x.is_static_method(): ps=['i']+ps; used={0}|{i+1 for i in used}
                    D[key(x,f)]=(cls(x.result_type,True),ps,sorted(used),x.type.is_function_variadic(),f,x.spelling)
            if x.kind==K.CALL_EXPR:
                ch=list(x.get_children())
                if ch:
                    t=strip(ch[0]); d=t.referenced if t.kind in(K.DECL_REF_EXPR,K.MEMBER_REF_EXPR) else None
                    if d and (d.kind==K.FUNCTION_DECL or (d.kind==K.CXX_METHOD and not d.is_virtual_method())):
                        used=parent_used(c,x) and not (c.kind==K.CSTYLE_CAST_EXPR and c.type.kind==T.VOID)
                        # value used?  statement position of compound/if bodies counts as unused unless it is a condition
                        if c.kind in(K.IF_STMT,K.WHILE_STMT,K.SWITCH_STMT) and next(iter(c.get_children()))==x: used=True
                        ft=fn_type(ch[0]) if d.kind==K.FUNCTION_DECL else d.type.get_canonical()
                        args=[cls(z.type) for z in x.get_arguments()]
                        if ft and ft.kind==T.FUNCTIONPROTO: args[:len(ft.argument_types())]=[cls(z) for z in ft.argument_types()][:len(args)]
                        if d.kind==K.CXX_METHOD and not d.is_static_method(): args=['i']+args
                        C.append((g,key(d,f),cls(ft.get_result() if ft else x.type,True),args,used,f,x.location.line))
            walk(x,g,None)
    walk(tu.cursor,None,None)
    return f,D,C,err
if __name__=='__main__':
    os.chdir(ROOT); sys.path.insert(0,'dreamcast/tools'); import gen_build
    F=[f for f in gen_build.sources() if f.startswith('src/')]; pre=tuple(sys.argv[1:]) or ('',)
    with Pool(4) as P: R=P.map(job,F,chunksize=8)
    D={}
    for f,d,c,e in R: D.update(d)
    n=collections.Counter(); out=[]
    def rep(kind,ff,l,g,t,msg):
        df=D[t][4] if t in D else ''; t=t.split(':')[-1]
        if ff.startswith(pre) or df.startswith(pre): n[kind]+=1; out.append(f'{ff}:{l}: {kind}: {g} -> {t} ({df}): {msg}')
    for f,d,c,e in R:
        for l,o,m in e:
            if f.startswith(pre): n[o]+=1; out.append(f'{f}:{l}: {o}: {m}')
        for g,t,r,a,u,ff,l in c:
            if t not in D: continue
            rr,ps,us,va,df,_=D[t]; need=max(us)+1 if us else 0
            if len(a)<need and not va: rep('missing-args',ff,l,g,t,f'passes {len(a)}, callee uses {need}')
            for i,(x,y) in enumerate(zip(a,ps)):
                if x!=y and i in us: rep('arg-class',ff,l,g,t,f'argument {i+1} is {x}, parameter is {y}')
            if u and r!='v' and rr=='v': rep('void-result',ff,l,g,t,'result of a void function is used')
            elif u and r!='v' and r!=rr: rep('result-class',ff,l,g,t,f'returns {rr}, used as {r}')
    print('\n'.join(sorted(out))); print('TOTAL',dict(n))
