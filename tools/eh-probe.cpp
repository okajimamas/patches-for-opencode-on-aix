// Checks that the callee-saved registers keep their values across a C++ throw and catch.
// OpenTUI catches C++ exceptions in its layout code. LLVM libunwind on powerpc64 Linux loses CR2-CR4.
// Build with the compiler and flags that build-aix.sh uses for C++, then run: exit status 0 means ok.
#include <cstdio>
#include <new>
__attribute__((noinline)) void thrower(int n){
  unsigned long v = n ? 0UL : ~0UL;
  asm volatile("mtcrf 0x38,%0"::"r"(v):"cr2","cr3","cr4");
  asm volatile("li 14,1\n li 20,2":::"r14","r20");
  asm volatile("fsub 14,14,14\n fsub 31,31,31":::"fr14","fr31");
  throw std::bad_alloc();
}
__attribute__((noinline)) int catcher(int n){
  try { thrower(n); } catch (const std::bad_alloc&) { return 1; }
  return 0;
}
int main(){
  int bad=0;
  for(int n=0;n<2;n++){
    unsigned long before = n ? 0x00EEE000UL & 0x00FFF000UL : 0x00111000UL, after, r;
    double f=1.5+n, g;
    asm volatile("mtcrf 0x38,%0"::"r"(before):"cr2","cr3","cr4");
    asm volatile("li 14,77\n li 20,78":::"r14","r20");
    asm volatile("fmr 14,%0\n fmr 31,%0"::"d"(f):"fr14","fr31");
    int c = catcher(n);
    unsigned long r14,r20;
    asm volatile("mfcr %0\n mr %1,14\n mr %2,20\n fadd %3,14,31":"=&r"(after),"=&r"(r14),"=&r"(r20),"=d"(g));
    after&=0x00FFF000UL;
    int ok = after==before && r14==77 && r20==78 && g==2*f;
    printf("caught=%d cr before=%06lx after=%06lx r14=%lu r20=%lu f=%g %s\n",c,before,after,r14,r20,g,ok?"ok":"LOST"); bad|=!ok;
  }
  return bad;
}
