// Integer cyclic cellular automaton; freestanding, no libc.
#define MAX (1024 * 1024)
static unsigned grids[2][MAX];
__attribute__((export_name("ptr"))) unsigned *ptr(unsigned bank) { return grids[bank & 1]; }
__attribute__((export_name("step"))) void step(unsigned n, unsigned bank) {
  if (n < 1 || n > 1024) return;
  unsigned *a=ptr(bank), *b=ptr(bank^1), m=n-1;
  for(unsigned y=0;y<n;y++) for(unsigned x=0;x<n;x++) {
    unsigned i=y*n+x,s=a[i],t=(s+1)%12,c=0;
    for(int dy=-1;dy<=1;dy++) for(int dx=-1;dx<=1;dx++)
      if(dx||dy) c+=a[((y+dy)&m)*n+((x+dx)&m)]==t;
    b[i]=c>=2?t:s;
  }
}
