import io, subprocess, tarfile
def deb_binary(package, name, member=None):
    members = subprocess.check_output(['ar', 't', str(package)], text=True).splitlines()
    payloads = [member for member in members if member.startswith('data.tar')]
    if len(payloads) != 1:
        raise ValueError('expected one Debian data archive')
    payload = subprocess.check_output(['ar', 'p', str(package), payloads[0]])
    with tarfile.open(fileobj=io.BytesIO(payload), mode='r:*') as archive:
        matches = [m for m in archive.getmembers()
                   if m.name.lstrip('./') in ((member,) if member else ('usr/bin/' + name, 'bin/' + name))]
        if len(matches) != 1 or not matches[0].isfile():
            raise ValueError('expected one ordinary binary member: ' + name)
        return archive.extractfile(matches[0]).read()


