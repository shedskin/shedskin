
def add1(x): return x+1

def add2(x): return x+2

class Klass:
    def __init__(self, name):
        self.name = name


def test_dict():
    d = {1: "2", 2: "4"}
    assert sorted(d.keys()) == [1, 2]
    assert sorted(d.values()) == ['2', '4']
    assert sorted(d.items()) == [(1, '2'), (2, '4')]



def test_dict_get():
    assert {"wah": 2}.get("aap", 3) == 3 # dict.get problem

def test_dict_del():
    d = {1: 4, 2: 5}
    del d[1]
    assert d == {2 : 5}

def test_setdefault():
    a={}
    a.setdefault(1,[]).append(1.0)
    assert a == {1: [1.0]}

    # an existing key gives its value, not the default
    b = {'a': 'p'}
    assert b.setdefault('a') == 'p'
    assert b.setdefault('a', 'q') == 'p'
    assert b.setdefault('b', 'r') == 'r'
    assert b.setdefault('b') == 'r'
    assert b.setdefault('c') is None
    assert sorted(b) == ['a', 'b', 'c']
    assert b['c'] is None

    c = {1: 2}
    assert c.setdefault(1, 5) == 2
    assert c.setdefault(3, 6) == 6
    assert c.setdefault(3, 7) == 6
    assert c.setdefault(1, 9) + 1 == 3
    assert c == {1: 2, 3: 6}

    d = {1: [1.0]}
    e = d.setdefault(1)
    assert e == [1.0]

def test_misc():
    a = {}
    a[1.0] = 1
    assert a[1.0] == 1

    b = {}
    b[1] = 1.0
    assert b[1] == 1.0

    c = {}
    c[4] = 1.0
    assert c[4] == 1.0

    d = {}
    d[4] = 1.0
    assert 4 in d

def test_complex_keys():
    t = (1, 2, 3)
    v = (1,)
    w = (1, 2, 3)

    e = {}

    e[t] = 1
    e[v] = 2
    e[w] = 3

    assert e[t] == 3
    assert e[v] == 2
    assert e[w] == 3

    assert e == {(1, 2, 3): 3, (1,): 2}

def test_instance_value():
    d = {}
    key = 'cicero'
    d[key] = Klass(key)
    assert d[key].name == 'cicero'


def test_negative_keys():
    d = {-1: 2}
    assert d[-1] == 2


def test_items():
    e = {}
    e[4] = 1.0
    assert list(e.items()) == [(4, 1.0)]

    assert sorted(dict([[1, 2], (3, 4)]).items()) == [(1, 2), (3, 4)]
    assert sorted(dict(["ab", "cd"]).items()) ==  [('a', 'b'), ('c', 'd')]
    assert sorted(dict(set([(1, 2.0), (3, 4.0)])).items()) == [(1, 2.0), (3, 4.0)]


# def test_func_as_value(): ## TODO: contained functions not supported
    # g = {}
    # g['f1'] = add1
    # g['f2'] = add2
    # assert g['f1'](10) == 11
    # assert g['f2'](10) == 12

    # g[1] = add1
    # g[2] = add2
    # assert g[1](10) == 11
    # assert g[2](10) == 12


def test_dict_fromkeys():
    assert dict.fromkeys([1, 2, 3]) == {1: None, 2: None, 3: None}
    assert dict.fromkeys([1, 2, 3], 7) == {1: 7, 2: 7, 3: 7}
    assert dict.fromkeys([1, 2, 3], 4.0) == {1: 4.0, 2: 4.0, 3: 4.0}
    assert dict.fromkeys([1, 2, 3], "abc") == {1: 'abc', 2: 'abc', 3: 'abc'}

    f = dict.fromkeys(Bert(), 'ahoi')
    assert f[5] == 'ahoi'
    assert len(f) == 3


def test_pop():
    d = {-1: 2, 12: 24}

    assert d.pop(-1) == 2
    assert d.pop(7, 8) == 8
    assert d.pop(12, 9) == 24

    assert len(d) == 0


def test_pop_no_default():
    # pop(k) without a default never returns None (1028-A1)
    d = {'a': 1, 'b': 2}
    x = d.pop('a')
    assert x + 1 == 2
    assert d.pop('b') + 10 == 12
    f = {'a': 1.5}
    assert f.pop('a') * 2 == 3.0
    b = {'a': True}
    assert b.pop('a') + 1 == 2
    try:
        d.pop('c')
        assert False
    except KeyError as e:
        assert str(e) == "'c'"


def test_popitem():
    d = {1: 'a', 2: 'b', 3: 'c'}
    seen = []
    while d:
        k, v = d.popitem()
        assert v == 'abc'[k - 1]
        assert k not in d
        seen.append(k)
    assert sorted(seen) == [1, 2, 3]
    assert len(d) == 0

    try:
        d.popitem()
        assert False
    except KeyError as e:
        assert str(e) == "'popitem(): dictionary is empty'"

    # usable again afterwards
    d[4] = 'd'
    assert d.popitem() == (4, 'd')

    f = {'x': 1.5}
    kv = f.popitem()
    assert kv == ('x', 1.5)
    assert len(f) == 0


def test_update():
    # dict
    d = {1: '2', 2: '4'}
    e = {2: '5', 3: '6'}

    result = {1: '2', 2: '5', 3: '6'}
    d.update(e)
    assert d == result

    # iterable
    g = {1: '2', 2: '4'}
    g.update([(2, '5'), (3, '6')])
    assert g == result


def test_merge():
    # |, |= dict
    d = {1: '2', 2: '4'}
    e = {2: '5', 3: '6'}

    result = {1: '2', 2: '5', 3: '6'}
    assert d | e == result

    d |= e
    assert d == result

    # |= iterable
    g = {1: '2', 2: '4'}
    g |= [(2, '5'), (3, '6')]
    assert g == result

    # the result also takes the key/value types of the other operand
    h = {}
    for i in range(3):
        h = h | {i: str(i)}
    assert h == {0: '0', 1: '1', 2: '2'}

    j = {}
    for i in range(3):
        j = {str(i): i} | j
    assert j == {'0': 0, '1': 1, '2': 2}


class Bert:
    def __init__(self):
        self.values = [4,5,6]

    def __iter__(self):
        return iter(self.values)


def test_frozendict():
    # init
    g = frozendict({7: '8', 8: '9'})
    assert len(g) == 2
    assert g[7] == '8'
    assert g[8] == '9'
    h = frozendict([(7, '8'), (8, '9')])
    assert g == h
    a = frozendict(['ab', 'cd'])
    assert a['a'] == 'b'
    assert a['c'] == 'd'

    # hash
    f = frozendict({20: '30'})
    s = set([f, f])
    assert len(s) == 1
    t = set([f])
    assert t == s
    assert hash(f) != -1
    # keys and values are hashed as pairs
    assert hash(frozendict({1: 2, 3: 4})) != hash(frozendict({1: 4, 3: 2}))
    assert hash(frozendict({1: 1})) != hash(frozendict({2: 2}))
    assert hash(frozendict({1: 1})) != hash(frozendict({}))
    assert hash(frozendict({1: 2, 3: 4})) == hash(frozendict({3: 4, 1: 2}))

    # copy
    j = g.copy()
    assert j == g

    # or/ior
    k = frozendict({8: '10', 9: '12'})
    assert g | k == frozendict({7: '8', 8: '10', 9: '12'})

    oldk = k
    k |= g
    assert k == k | g
    assert len(oldk) == 2
    assert len(k) == 3

    # fromkeys
    z = frozendict.fromkeys('bahh')
    assert z == frozendict({'b': None, 'a': None, 'h': None})

    q = frozendict.fromkeys(Bert(), 'ahoi')
    assert q[5] == 'ahoi'
    assert len(q) == 3

    # str/repr
    assert str(f) == "frozendict({20: '30'})"
    assert repr(f) == "frozendict({20: '30'})"

    # abstract TODO


def test_view_len_bool():
    # regression test: the keys()/values()/items() views never overrode
    # __len__, so they fell back to pyobj's default of 1 (and so were
    # always truthy)
    d = {'a': 1, 'b': 2, 'c': 3}
    assert len(d.keys()) == 3
    assert len(d.values()) == 3
    assert len(d.items()) == 3
    assert bool(d.keys()) and bool(d.values()) and bool(d.items())

    e = {'x': 1}
    del e['x']
    assert len(e.keys()) == 0
    assert len(e.values()) == 0
    assert len(e.items()) == 0
    assert not e.keys()
    assert not e.values()
    assert not e.items()

    # views are live
    e['y'] = 2
    e['z'] = 3
    assert len(e.keys()) == 2
    assert len(e.items()) == 2
    assert e.values()


def test_keyerror_message():
    # str(KeyError) is repr(key), whether we raise it in an exe or (as an
    # actual KeyError(key)) from an extension module
    d = {1: 'a'}
    try:
        d[42]
        assert False
    except KeyError as e:
        assert str(e) == '42'

    s = {'x': 1}
    try:
        del s['zz']
        assert False
    except KeyError as e:
        assert str(e) == "'zz'"

    try:
        s.pop('zz')
        assert False
    except KeyError as e:
        assert str(e) == "'zz'"

    t = {(1, 2): 'a'}
    try:
        t[(3, 4)]
        assert False
    except KeyError as e:
        assert str(e) == '(3, 4)'


def test_dict_churn():
    # many inserts and deletes (erased slots, rehashing)
    d = {}
    for i in range(2000):
        d[i] = i * 2
    for i in range(0, 2000, 2):
        del d[i]
    assert len(d) == 1000
    assert all(d[i] == i * 2 for i in range(1, 2000, 2))
    assert 4 not in d
    for i in range(0, 2000, 2):
        d[i] = -i
    assert len(d) == 2000 and d[4] == -4 and d[5] == 10
    for i in range(2000):
        d.pop(i)
    assert d == {}
    s = {}
    for i in range(500):
        s[str(i)] = [i]
    for i in range(500):
        if i % 3:
            del s[str(i)]
    assert sorted(s) == sorted(str(i) for i in range(0, 500, 3))
    assert s['3'] == [3]


class NeverEqualKey:
    def __eq__(self, other):
        return False

    def __hash__(self):
        return 1


def test_dict_key_identity():
    # like CPython, key lookup checks identity before calling __eq__
    a, b = NeverEqualKey(), NeverEqualKey()
    d = {a: 1, b: 2}
    assert len(d) == 2
    assert d[a] == 1 and d[b] == 2
    d[a] = 3
    assert len(d) == 2 and d[a] == 3
    assert a in d and a in set([a])
    corners = [(0, 0, 0), (255, 0, 0), (0, 255, 0)]
    dd = dict([(c, 1.0) for c in corners])
    for c in corners:
        dd[c] -= 0.5
    assert dd[(255, 0, 0)] == 0.5 and dd[corners[2]] == 0.5


def test_dict_convert():
    # regression test: a mapping argument with narrower key/value types
    # (ints, for a dict of floats) did not compile
    d = dict({1: 2})
    d[2] = 0.5
    assert sum(d.values()) == 2.5

    e = {1: 0.5}
    e.update({2: 3})
    e |= {3: 4}
    assert sorted(e.items()) == [(1, 0.5), (2, 3), (3, 4)]
    assert sum(e.values()) == 7.5

    f = dict({1: 2})
    f[0.5] = 3
    assert sum(f) == 1.5
    assert f[1] == 2


def test_dict_copy_into_empty():
    # a mapping copied into an empty dict (dict(d), {}.update(d), {} |= d) is
    # copied at once: the copy must stay independent of the original
    d = {1: 2, 3: 4}
    e = dict(d)
    e[5] = 6
    del e[1]
    assert sorted(d.items()) == [(1, 2), (3, 4)]
    assert sorted(e.items()) == [(3, 4), (5, 6)]

    f = {}
    f.update(d)
    f[7] = 8
    assert sorted(d.items()) == [(1, 2), (3, 4)]
    assert sorted(f.items()) == [(1, 2), (3, 4), (7, 8)]
    f.update(e)
    assert sorted(f.items()) == [(1, 2), (3, 4), (5, 6), (7, 8)]

    g = {}
    g |= d
    g[3] = 0
    assert sorted(d.items()) == [(1, 2), (3, 4)]
    assert sorted(g.items()) == [(1, 2), (3, 0)]

    h = {}
    h.update(h)
    assert len(h) == 0
    d.update(d)
    assert sorted(d.items()) == [(1, 2), (3, 4)]

    big = {}
    for i in range(1000):
        big[i] = i * i
    big2 = dict(big)
    for i in range(0, 1000, 2):
        del big2[i]
    assert len(big) == 1000 and len(big2) == 500
    assert big[10] == 100 and 10 not in big2 and big2[11] == 121


def test_view_repr():
    # (single-key dicts, as shedskin dicts do not preserve insertion order)
    d = {"a'b": 1}
    assert repr(d.keys()) == 'dict_keys(["a\'b"])'
    assert repr(d.values()) == 'dict_values([1])'
    assert repr(d.items()) == 'dict_items([("a\'b", 1)])'
    assert str(d.keys()) == 'dict_keys(["a\'b"])'
    assert '%s %r' % (d.values(), d.items()) == 'dict_values([1]) dict_items([("a\'b", 1)])'
    assert '{}'.format(d.keys()) == 'dict_keys(["a\'b"])'
    e = {7: [b'x']}
    k = e.keys()
    assert repr(k) == 'dict_keys([7])'
    assert repr(e.values()) == "dict_values([[b'x']])"
    assert repr(e.items()) == "dict_items([(7, [b'x'])])"
    del e[7]
    assert repr(k) == 'dict_keys([])'  # view is live
    e[8] = [b'y']
    assert repr(k) == 'dict_keys([8])'
    assert repr(e.values()) == "dict_values([[b'y']])"


def test_all():
    test_dict_copy_into_empty()
    test_dict_convert()
    test_dict_churn()
    test_dict()
    test_dict_get()
    test_dict_del()
    test_setdefault()
    test_misc()
    test_complex_keys()
    test_negative_keys()
    test_items()
    test_instance_value()
    # test_func_as_value()
    test_dict_fromkeys()
    test_pop()
    test_pop_no_default()
    test_popitem()
    test_update()
    test_merge()
    test_frozendict()
    test_view_len_bool()
    test_keyerror_message()
    test_dict_key_identity()
    test_view_repr()


if __name__ == "__main__":
    test_all()
