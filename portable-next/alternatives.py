import re
import subprocess as sp


def alternatives(src):
    location = "arch/X86/X86Mapping.c"
    path = src / location
    original = sp.check_output(["git", "-C", src, "show", "HEAD:"+location], text=True)
    corrected = path.read_text().split("/* Keep subsequent backend objects on their existing boundaries", 1)[0]
    assert "X86_mapping_extent" not in corrected
    common = "if (mode != CS_MODE_64)\n\t\t\t\t\twrites -= (counts & X86_MAPPING_LEGACY_WRITE_LIMIT) >> 12;"
    new_count = "writes -= ((counts >> 15) & (mode != CS_MODE_64)) << 3;"
    assert corrected.count(common)==1
    simpler_count = corrected.replace(common,new_count)

    size = """((x86_mapping_counts[i] >> 5) & 31);"""
    label = original.index("// special cases when regs_write[] depends on arch")
    match = original.index(size,label)
    assert original.count(size,label)==1
    without_restructuring = original[:match]+original[match:].replace(size,
        """((x86_mapping_counts[i] >> 5) & 31) -
					((((x86_mapping_counts[i] >> 15) &
					   (mode != CS_MODE_64))) << 3);""",1)
    start = corrected.index("\t\t\t\tconst bool aux = id == X86_RDTSCP;")
    end = corrected.index("\n\t\t\t} else {",start)
    packed_copies = corrected[:start] + """				if (id == X86_RDTSCP) {
					const uint16_t regs[] = { X86_REG_EAX, X86_REG_ECX, X86_REG_EDX };
					memcpy(d->regs_write, regs, sizeof(regs));
					d->regs_write_count = 3;
				} else {
					const uint16_t regs[] = { X86_REG_EAX, X86_REG_EDX };
					memcpy(d->regs_write, regs, sizeof(regs));
					d->regs_write_count = 2;
				}""" + corrected[end:]
    flag = """				const bool aux = id == X86_RDTSCP;
				d->regs_write[0] = X86_REG_EAX;
				d->regs_write[1] = aux ? X86_REG_ECX : X86_REG_EDX;
				d->regs_write_count = 2;
				if (aux) {
					d->regs_write[2] = X86_REG_EDX;
					d->regs_write_count = 3;
				}"""
    conditional_register = corrected[:start] + flag + corrected[end:]
    return path, {
        "default-count": without_restructuring,
        "branchless-count": simpler_count,
        "packed-copies": packed_copies,
        "conditional-register": conditional_register,
    }
