"""Build the existing 128-function AVX2/FMA scan stressor, not a real sample."""

from pathlib import Path

body = "typedef float v8 __attribute__((vector_size(32)));\n" + "\n".join(
    f"v8 s{k}(v8 *a,v8 *b,unsigned n) {{v8 r={{ {k}.0f }}; "
    "for(unsigned i=0;i<n;i++) r=r*a[i]+b[i]; return r;}"
    for k in range(128)
)
Path("build/simd.c").write_text(body)
