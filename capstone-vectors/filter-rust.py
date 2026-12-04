#!/usr/bin/env python3
"""Keep Cargo's profile-use fingerprints and apply the flag to selected crates."""
import json
import os
import sys

compiler, *args = sys.argv[1:]
if '--crate-name' in args and '--emit' in ' '.join(args):
    crate = args[args.index('--crate-name') + 1]
    own = os.environ['ICED_PROFILE_SCOPE']
    use = (own == 'libraries' and crate != 'iced_compare') or (own == 'callers' and crate == 'iced_compare')
    flags = [a for a in args if a.startswith('-Cprofile-use=')]
    if flags:
        assert len(flags) == 1
        if not use:
            args.remove(flags[0])
        with open(os.environ['ICED_PROFILE_INVOCATIONS'], 'a') as log:
            print(json.dumps(dict(crate=crate, trained=use)), file=log)
os.execvp(compiler, [compiler, *args])
