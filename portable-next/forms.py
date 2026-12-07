stem = '''
	cs_detail *detail = get_detail(MI);
#ifndef CAPSTONE_DIET
	const uint8_t *groups = insns[MI->Opcode].groups;
'''
tail = '''
#else
	detail->groups_count = 0;
#endif
'''
indexed = '''
		for (unsigned i = 1; groups[i]; ++i)
			add_group(MI, groups[i]);
'''
cursor = '''
		for (++groups; *groups; ++groups)
			add_group(MI, *groups);
'''
def write_first(head, loop):
    return stem.lstrip('\n')+head+loop.lstrip('\n')+'\t}'+tail

forms = {
    'count-index': write_first('''
	detail->groups_count = groups[0] != 0;
	if (groups[0]) {
		detail->groups[0] = groups[0];
''', indexed),
    'count-cursor': write_first('''
	detail->groups_count = groups[0] != 0;
	if (groups[0]) {
		detail->groups[0] = groups[0];
''', cursor),
    'init-index': write_first('''
	detail->groups_count = 0;
	if (groups[0]) {
		detail->groups[0] = groups[0];
		detail->groups_count = 1;
''', indexed),
    'init-cursor': write_first('''
	detail->groups_count = 0;
	if (groups[0]) {
		detail->groups[0] = groups[0];
		detail->groups_count = 1;
''', cursor),
    'branch-index': stem.lstrip('\n')+'''
	if (!groups[0]) {
		detail->groups_count = 0;
	} else {
		detail->groups[0] = groups[0];
		detail->groups_count = 1;
'''+indexed.lstrip('\n')+'\t}'+tail,
    'branch-cursor': stem.lstrip('\n')+'''
	if (!groups[0]) {
		detail->groups_count = 0;
	} else {
		detail->groups[0] = groups[0];
		detail->groups_count = 1;
'''+cursor.lstrip('\n')+'\t}'+tail,
    'indexed-count': stem.lstrip('\n')+'''
	const unsigned start = groups[0] != 0;
	if (start)
		detail->groups[0] = groups[0];
	detail->groups_count = start;
	for (unsigned i = start; groups[i]; ++i)
		add_group(MI, groups[i]);
'''+tail,
    'cursor-count': stem.lstrip('\n')+'''
	const unsigned start = groups[0] != 0;
	if (start)
		detail->groups[0] = groups[0];
	detail->groups_count = start;
	for (groups += start; *groups; ++groups)
		add_group(MI, *groups);
'''+tail,
}
