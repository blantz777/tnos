# 1 "setsp.c"
 












# 56 "setsp.c"



        .file   "setsp.s"
        .globl  _setstack
_setstack:
        movl    %esp, %ebp
        movl    _newstackptr, %esp
        jmp     *(%ebp)
        .align  4


# 76 "setsp.c"


# 86 "setsp.c"


# 96 "setsp.c"












