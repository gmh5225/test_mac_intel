from pathlib import Path
import hashlib
import subprocess as sp

def digest(data):
    return hashlib.sha256(data).hexdigest()

def select(w, tracer, cases):
    totals = {'openssl-ifma':3277, 'libmvec-amd64':25021}
    work = {}
    reports = {}
    for name, total in totals.items():
        for mode in ('1', '2'):
            _, binary, index, bits = cases[name + '/' + mode]
            assert int(bits) == 64
            original = [tuple(map(int, line.split())) for line in index.read_text().splitlines()]
            raw = sp.check_output([tracer, binary, index, mode])
            trace = iter(raw.decode().splitlines())
            groups = {g:[] for g in ('split','direct','generic')}
            counts = {'direct':0, 'generic':0}
            for extent in original:
                marker = next(trace).split()
                assert marker[0] == 'extent' and tuple(map(int, marker[1:])) == extent
                offset, length, ip = extent
                position = 0
                begin = 0
                previous = None
                def close_range():
                    row = (offset + begin, position - begin, ip + begin)
                    assert row[1] > 0
                    groups[previous].append(row)
                    groups['split'].append(row)
                while position < length:
                    slow, at, size, address = map(int, next(trace).split())
                    assert slow in (0,1) and at == offset + position and address == ip + position
                    assert 0 < size <= min(15, length - position)
                    group = 'generic' if slow else 'direct'
                    if group != previous:
                        if previous is not None:
                            close_range()
                        begin, previous = position, group
                    counts[group] += 1
                    position += size
                close_range()
                assert position == length
            assert next(trace, None) is None and sum(counts.values()) == total and min(counts.values()) > 0
            assert sum(row[1] for row in groups['split']) == sum(row[1] for row in original)
            assert len(groups['split']) == len(groups['direct']) + len(groups['generic'])
            stats = {}
            for group, ranges in {'whole':original, **groups}.items():
                path = index
                if group != 'whole':
                    path = w / f'{name}-{mode}-{group}.tsv'
                    path.write_text(''.join('%d %d %d\n' % row for row in ranges))
                records = counts.get(group, total)
                work[name,mode,group] = (binary, path, bits, records)
                stats[group] = dict(records=records, spans=len(ranges),
                                    bytes=sum(row[1] for row in ranges), index_sha256=digest(path.read_bytes()))
            reports[name+'/'+mode] = dict(binary=digest(binary.read_bytes()), trace_sha256=digest(raw), groups=stats)
    return work, reports

