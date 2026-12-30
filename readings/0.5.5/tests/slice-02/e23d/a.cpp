extern "C" int twice(int (*)(int), int);
asm(".text\n.globl twice\n.type twice,@function\ntwice:\n subq $8,%rsp\n movq %rdi,%rax\n movl %esi,%edi\n CALL *%rax\n addq $8,%rsp\n RET\n");
static int inc(int x) { return x + 1; }
int main() { return twice(inc, 4); }
