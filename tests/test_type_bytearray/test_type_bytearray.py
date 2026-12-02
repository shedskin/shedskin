_gen_consumed = []

def _gen_five():
    for i in [1, 2, 3, 4, 5]:
        _gen_consumed.append(i)
        yield i


def test_bytearray():
    BLA = bytearray(b'bla')
    BA = bytearray(b'-')
    A = bytearray(b'a')
    B = bytearray(b'b')
    C = bytearray(b'c')

    assert BLA.__class__.__name__ == 'bytearray'

    assert BA.join([A, B, C]) == bytearray(b'a-b-c')
    assert BLA.startswith((b'bla', b'xx'))
    assert not BLA.startswith((b'xx', b'yy'))
    assert BLA.endswith((b'la', b'xx'))
    assert not BLA.endswith((b'xx', b'yy'))
    assert BA.expandtabs() == bytearray(b'-')
    assert BA.upper() == bytearray(b'-')
    assert BA.lower() == bytearray(b'-')
    assert BA.replace(A, B) == bytearray(b'-')
    assert BA.swapcase() == bytearray(b'-')
    assert BA.split() == [bytearray(b'-')]
    assert BA.rsplit() == [bytearray(b'-')]
    assert BA.strip() == bytearray(b'-')
    assert BA.lstrip() == bytearray(b'-')
    assert BA.rstrip() == bytearray(b'-')
    assert BA.center(10) == bytearray(b'    -     ')
    assert bytearray(b'-').zfill(10) == bytearray(b'-000000000')
    assert bytearray(b'42').zfill(5) == bytearray(b'00042')
    assert bytearray(b'-42').zfill(5) == bytearray(b'-0042')
    assert bytearray(b'+42').zfill(5) == bytearray(b'+0042')
    assert bytearray(b'-42').zfill(2) == bytearray(b'-42')
    assert BA.ljust(10) == bytearray(b'-         ')
    assert BA.rjust(10) == bytearray(b'         -')
    assert BA.title() == bytearray(b'-')
    assert BA.capitalize() == bytearray(b'-')
    assert bytearray(b'').capitalize() == bytearray(b'')
    assert bytearray(b'BLA BLA').capitalize() == bytearray(b'Bla bla')
    assert bytearray(b'bLA bLA').capitalize() == bytearray(b'Bla bla')
    assert BA.splitlines() == [bytearray(b'-')]
    assert BLA.partition(A)
    assert BLA.rpartition(B)
    assert BLA[1] == ord('l')
    assert BLA[1:] == bytearray(b'la')
    assert BLA[::-1] == bytearray(b'alb')
    assert BLA+BLA == bytearray(b'blabla')
    assert 3*BLA == bytearray(b'blablabla')
    assert BLA*3 == bytearray(b'blablabla')


def test_bytearray_clear():
    ba = bytearray(b'bla')
    ba.clear()
    assert ba == bytearray(b'')


def test_bytearray_resize():
    b = bytearray(b'blup')
    b.resize(2)
    assert b == b'bl'
    b.resize(4)
    assert b == b'bl\x00\x00'


def test_bytearray_getitem():
    ba = bytearray(b'bla')
    assert ba[1] == ord('l')


def test_bytearray_append():
    ba = bytearray(b'bla')
    ba.append(81)
    ba.append(187)
    assert ba == bytearray(b'blaQ\xbb')


def test_bytearray_del():
    ba = bytearray(b'bla')
    del ba[1]
    assert ba == bytearray(b'ba')
    del ba[-2]
    assert ba == bytearray(b'a')


def test_bytearray_copy():
    ba = bytearray(b'bla')
    ba.copy() == bytearray(b'bla')


def test_bytearray_concat():
    ba = bytearray(b'bla')
    assert 2*ba == bytearray(b'blabla')
    assert ba*2 == bytearray(b'blabla')
    assert ba+ba == bytearray(b'blabla')


def test_bytearray_pop():
    ba = bytearray(b'bla')
    assert ba.pop(0) == ord('b')
    assert ba.pop() == ord('a')
    assert ba == bytearray(b'l')


def test_bytearray_extend():
    ba = bytearray(b'bla')
    BA = bytearray(b'-')
    ba.extend([1,2])
    assert ba == bytearray(b'bla\x01\x02')
    ba.extend(b'ab')
    assert ba == bytearray(b'bla\x01\x02ab')
    ba.extend(BA)
    assert ba == bytearray(b'bla\x01\x02ab-')


def test_bytearray_reverse():
    ba = bytearray(b'bla')
    ba.reverse()
    assert ba == bytearray(b'alb')


def test_bytearray_remove():
    ba = bytearray(b'bla')
    ba.remove(ord('l'))
    assert ba == bytearray(b'ba')


def test_bytearray_addition_assign():
    ba = bytearray(b'bla')
    A = bytearray(b'a')
    B = bytearray(b'b')
    ba += A + B
    assert ba == bytearray(b'blaab')
    ba *= 2
    assert ba == bytearray(b'blaabblaab')
    ba2 = ba
    ba *= 1
    assert ba == bytearray(b'blaabblaab')
    assert ba is ba2
    ba *= 0
    assert ba == bytearray(b'')
    assert ba is ba2
    ba = bytearray(b'abc')
    ba *= -1
    assert ba == bytearray(b'')
    ba = bytearray(b'x')
    ba *= 3
    assert ba == bytearray(b'xxx')
    by = b'ab'
    by *= 0
    assert by == b''


def test_bytearray_insert():
    ba = bytearray(b'bla')
    ba.insert(1, ord('u'))
    assert ba == bytearray(b'bula')
    ba.insert(-2, ord('w'))
    assert ba == bytearray(b'buwla')


def test_bytearray_insert_out_of_range():
    # out-of-range indices should clamp, like list.insert, not raise
    ba = bytearray(b'bla')
    ba.insert(100, ord('x'))
    assert ba == bytearray(b'blax')

    ba2 = bytearray(b'bla')
    ba2.insert(-100, ord('y'))
    assert ba2 == bytearray(b'ybla')


def test_bytearray_hash():
    try:
        h = hash(bytearray(b'bla'))
    except TypeError:
        return
    assert False


def test_bytearray_slice():
    ba = bytearray(b'blablabla')
    BLA = bytearray(b'bla')
    ba[1:4] = [ord('c'), ord('d')]
    assert ba ==  bytearray(b'bcdlabla')
    ba[1:4] = BLA
    assert ba == bytearray(b'bblaabla')
    del ba[::2]
    assert ba == bytearray(b'baba')


def test_bytearray_extended_slice_size_mismatch_message():
    # regression test: bytearray's extended-slice assignment used to
    # delegate straight to list's size-mismatch error, which says
    # "attempt to assign sequence of size N ..."; CPython's bytearray says
    # "attempt to assign bytes of size N ..." instead.
    ba = bytearray(b'abcdef')
    error = ''
    try:
        ba[::2] = [1, 2]
    except ValueError as e:
        error = str(e)
    assert error == 'attempt to assign bytes of size 2 to extended slice of size 3'
    assert ba == bytearray(b'abcdef')  # left untouched on error

    error = ''
    try:
        ba[::2] = b'xy'
    except ValueError as e:
        error = str(e)
    assert error == 'attempt to assign bytes of size 2 to extended slice of size 3'

    # sanity check: matching sizes still work
    ba[::2] = [10, 20, 30]
    assert ba == bytearray(bytes([10, 98, 20, 100, 30, 102]))

    # negative step must use the same wording too
    ba3 = bytearray(b'abcdef')
    error = ''
    try:
        ba3[5:1:-2] = [1, 2, 3]
    except ValueError as e:
        error = str(e)
    assert error == 'attempt to assign bytes of size 3 to extended slice of size 2'
    ba3[5:1:-2] = [1, 2]
    assert ba3 == bytearray(b'abc\x02e\x01')

    # the RHS iterable must be fully consumed (materialized) before the
    # length check, matching CPython -- and the target left untouched if it
    # raises, matching the pyiter overload's checked/rebuilt-then-assign
    # cases above.
    _gen_consumed.clear()
    ba4 = bytearray(b'abcdef')
    error = ''
    try:
        ba4[::2] = _gen_five()
    except ValueError as e:
        error = str(e)
    assert error == 'attempt to assign bytes of size 5 to extended slice of size 3'
    assert _gen_consumed == [1, 2, 3, 4, 5]
    assert ba4 == bytearray(b'abcdef')


def test_bytearray_slice_assign():
    # slice assignment writes the bytearray's storage directly; pin its
    # semantics for each slice shape against CPython's

    # step 1: same size, grow, shrink, and out-of-range/negative bounds
    ba = bytearray(b'abcdef')
    ba[1:3] = b'XY'
    assert ba == bytearray(b'aXYdef')
    ba[1:3] = b'1234'
    assert ba == bytearray(b'a1234def')
    ba[1:5] = b'-'
    assert ba == bytearray(b'a-def')
    ba[4:2] = b'++'  # start > stop inserts at start
    assert ba == bytearray(b'a-de++f')
    ba[-3:] = b''
    assert ba == bytearray(b'a-de')
    ba[-100:2] = b'AB'
    assert ba == bytearray(b'ABde')
    ba[100:] = b'!'
    assert ba == bytearray(b'ABde!')
    ba[::1] = b'xy'  # an explicit step of 1 still resizes
    assert ba == bytearray(b'xy')
    ba[:] = bytearray(b'whole')
    assert ba == bytearray(b'whole')

    # extended slices: step 2, negative steps
    ba = bytearray(b'abcdef')
    ba[::2] = b'XYZ'
    assert ba == bytearray(b'XbYdZf')
    ba[::-2] = b'123'
    assert ba == bytearray(b'X3Y2Z1')
    ba[4:0:-3] = bytearray(b'pq')
    assert ba == bytearray(b'XqY2p1')
    ba[-1:-7:-1] = b'uvwxyz'
    assert ba == bytearray(b'zyxwvu')

    # an empty value deletes an extended slice's selection
    ba = bytearray(b'abcdef')
    ba[::2] = b''
    assert ba == bytearray(b'bdf')
    ba[::-2] = bytearray()
    assert ba == bytearray(b'd')
    ba[5:1:2] = b''
    assert ba == bytearray(b'd')

    # the value aliasing the target
    t = bytearray(b'abcdefgh')
    t[0:4] = t[4:8]
    assert t == bytearray(b'efghefgh')
    t = bytearray(b'abcdef')
    t[::2] = t[:3]
    assert t == bytearray(b'abbdcf')
    t[:] = t
    assert t == bytearray(b'abbdcf')
    t[2:4] = t
    assert t == bytearray(b'ababbdcfcf')
    t = bytearray(b'abc')
    t[::-1] = t
    assert t == bytearray(b'cba')

    # iterable values: lists and generators
    t = bytearray(b'abc')
    t[1:2] = [65, 66, 67]
    assert t == bytearray(b'aABCc')
    _gen_consumed.clear()
    t[:1] = _gen_five()
    assert t == bytearray(b'\x01\x02\x03\x04\x05ABCc')
    assert _gen_consumed == [1, 2, 3, 4, 5]
    t[::3] = (i * 2 for i in range(3))
    assert t == bytearray(b'\x00\x02\x03\x02\x05A\x04Cc')

    # a length mismatch leaves the target untouched
    t = bytearray(b'abcdefg')
    error = ''
    try:
        t[1::2] = b'xy'
    except ValueError as e:
        error = str(e)
    assert error == 'attempt to assign bytes of size 2 to extended slice of size 3'
    assert t == bytearray(b'abcdefg')


def test_bytearray_misc():
    assert bytearray() == bytearray(b'')
    assert bytearray([1, 2, 3]) == bytearray(b'\x01\x02\x03')
    assert bytearray(0) == bytearray(b'')
    assert bytearray(4) == bytearray(b'\x00\x00\x00\x00')
    assert bytearray(7) == bytearray(b'\x00\x00\x00\x00\x00\x00\x00')
    assert bytearray(b"hop") == bytearray(b'hop')
    assert bytearray(bytearray(7)) == bytearray(b'\x00\x00\x00\x00\x00\x00\x00')
    assert bytearray(bytes(7)) == bytearray(b'\x00\x00\x00\x00\x00\x00\x00')
    assert b"hop %s" % bytearray(b"hup") == b'hop hup'
    # bytearray % ... gives a bytearray
    assert repr(bytearray(b'a%db') % 5) == "bytearray(b'a5b')"
    assert repr(bytearray(b'%d-%d') % (1, 2)) == "bytearray(b'1-2')"
    t = (3, 4)
    assert repr(bytearray(b'%d-%d') % t) == "bytearray(b'3-4')"
    assert repr(bytearray(b'%s|%d') % (b'q', 7)) == "bytearray(b'q|7')"
    ba = bytearray(b'%s') % b'x'
    ba.append(65)
    assert ba == b'xA'
    assert repr(b'%s' % bytearray(b'x')) == "b'x'"
    assert list(bytearray(4)) == [0,0,0,0]


def test_bytearray_out_of_range():
    # bytearray(<iterable of ints>) only accepts values in range(0, 256);
    # out-of-range values used to be silently truncated to a single byte
    assert bytearray([0, 255]) == bytearray(b'\x00\xff')

    error = ''
    try:
        bytearray([300])
    except ValueError as e:
        error = str(e)
    assert error == 'byte must be in range(0, 256)'

    error = ''
    try:
        bytearray([-1])
    except ValueError as e:
        error = str(e)
    assert error == 'byte must be in range(0, 256)'

    error = ''
    try:
        bytearray([0, 255, 256])
    except ValueError as e:
        error = str(e)
    assert error == 'byte must be in range(0, 256)'

    error = ''
    try:
        bytearray(-1)
    except ValueError as e:
        error = str(e)
    assert error == 'negative count'


def test_bytearray_mutate_out_of_range():
    # setting/adding values outside range(0, 256) used to be silently
    # truncated to a single byte (or -1 was accepted, except by __setitem__)
    b = bytearray(b'ab\x00')
    for v in [256, 300, -1]:
        error = ''
        try:
            b[0] = v
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b.append(v)
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b.insert(0, v)
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b.extend([1, v])
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b[0:1] = [v]
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b[::2] = [v, 1]
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

        error = ''
        try:
            b.remove(v)
        except ValueError as e:
            error = str(e)
        assert error == 'byte must be in range(0, 256)'

    # nothing was changed
    assert b == bytearray(b'ab\x00')

    b[0] = 255
    b.append(0)
    b.insert(0, 255)
    b.extend([0, 255])
    assert b == bytearray(b'\xff\xffb\x00\x00\x00\xff')


def test_hex():
    b = bytearray.fromhex('aabb cc')
    assert b == bytearray(b'\xaa\xbb\xcc')
    assert b.hex() == 'aabbcc'
    assert b.hex(sep='?') == 'aa?bb?cc'
    assert b.hex(bytes_per_sep=2) == 'aabbcc'


def test_bytearray_maketrans():
    # like CPython, bytearray.maketrans returns bytes
    tb = bytearray.maketrans(b'abc', b'xyz')
    assert repr(tb[97:100]) == "b'xyz'"
    assert len(tb) == 256
    assert bytearray.maketrans(b'a', b'b')[97] == 98
    assert repr(bytearray(b'cab').translate(tb)) == "bytearray(b'zxy')"
    tb2 = bytearray.maketrans(bytearray(b'a'), bytearray(b'b'))
    assert tb2[97:99] == b'bb'
    try:
        bytearray.maketrans(b'ab', b'x')
        assert False
    except ValueError as e:
        assert str(e) == 'maketrans arguments must have same length'


def test_bytearray_take_bytes():
    # take all (n omitted)
    ba = bytearray(b'hello')
    b = ba.take_bytes()
    assert b == b'hello'
    assert ba == bytearray()
    assert len(ba) == 0
    assert hash(b) == hash(b'hello')  # result is immutable bytes

    # explicit None also takes all
    ba = bytearray(b'xyz')
    assert ba.take_bytes(None) == b'xyz'
    assert ba == bytearray()

    # the bytearray is independent afterwards
    ba = bytearray(b'hello')
    b = ba.take_bytes()
    ba.extend(b'xy')
    assert b == b'hello'
    assert ba == bytearray(b'xy')

    # partial take
    ba = bytearray(b'abc\ndef')
    n = ba.find(b'\n')
    data = ba.take_bytes(n + 1)
    assert data == b'abc\n'
    assert ba == bytearray(b'def')

    # remaining single byte stays mutable and unshared (CPython gh-156995)
    ba = bytearray(b'abc')
    assert ba.take_bytes(2) == b'ab'
    ba[0] = 0x42
    assert ba == bytearray(b'B')
    assert b'c' == bytes([99])

    # n equal to length, zero
    ba = bytearray(b'abc')
    assert ba.take_bytes(3) == b'abc'
    assert ba == bytearray()
    ba = bytearray(b'abc')
    assert ba.take_bytes(0) == b''
    assert ba == bytearray(b'abc')

    # negative n indexes from the end
    ba = bytearray(b'abcdef')
    assert ba.take_bytes(-2) == b'abcd'
    assert ba == bytearray(b'ef')
    ba = bytearray(b'abc')
    assert ba.take_bytes(-3) == b''
    assert ba == bytearray(b'abc')

    # empty
    ba = bytearray()
    assert ba.take_bytes() == b''
    assert ba.take_bytes(0) == b''

    # out of bounds
    ba = bytearray(b'abc')
    error = ''
    try:
        ba.take_bytes(4)
    except IndexError as e:
        error = str(e)
    assert error == "can't take 4 bytes outside size 3"
    error = ''
    try:
        ba.take_bytes(-4)
    except IndexError as e:
        error = str(e)
    assert error == "can't take -1 bytes outside size 3"
    assert ba == bytearray(b'abc')


def test_unchanged_results_are_copies():
    # methods that leave the value unchanged must not return the bytearray itself
    b = bytearray(b'ab')
    for i in range(6):
        if i == 0: c = b.ljust(1)
        elif i == 1: c = b.rjust(2)
        elif i == 2: c = b.center(0)
        elif i == 3: c = b.zfill(1)
        elif i == 4: c = b.removeprefix(b'x')
        else: c = b.removesuffix(b'x')
        assert c == b
        assert c is not b
        c.append(49)
        assert b == bytearray(b'ab')
    assert b.removeprefix(b'a') == bytearray(b'b')
    assert isinstance(b.removeprefix(b'a'), bytearray)
    assert isinstance(b.removesuffix(b'b'), bytearray)


def test_split_translate_types():
    # (repr, as isinstance(x, bytearray) is not supported)
    ba = bytearray(b'a b,c')
    for part in ba.split() + ba.rsplit() + ba.split(b',') + ba.rsplit(b',', 1) + ba.split(None, 0):
        assert repr(part).startswith('bytearray(')
    assert repr(ba.split()) == "[bytearray(b'a'), bytearray(b'b,c')]"
    assert repr(ba.rsplit(b',')) == "[bytearray(b'a b'), bytearray(b'c')]"
    assert repr(ba.translate(None, b'a')) == "bytearray(b' b,c')"
    t = ba.translate(bytes(range(256)))
    assert repr(t) == "bytearray(b'a b,c')"
    t.append(49)
    assert ba == bytearray(b'a b,c')
    # and bytes stay bytes
    assert repr(b'a b'.split()) == "[b'a', b'b']"
    assert repr(b'ab'.translate(None, b'a')) == "b'b'"


def test_index_error_messages():
    # all of these used to say just 'index out of range'
    b = bytearray(b'a')
    error = ''
    try:
        b[7]
    except IndexError as e:
        error = str(e)
    assert error == 'bytearray index out of range'

    error = ''
    try:
        b[-2] = 1
    except IndexError as e:
        error = str(e)
    assert error == 'bytearray index out of range'

    error = ''
    try:
        del b[7]
    except IndexError as e:
        error = str(e)
    assert error == 'bytearray index out of range'

    error = ''
    try:
        b.pop(5)
    except IndexError as e:
        error = str(e)
    assert error == 'pop index out of range'

    error = ''
    try:
        bytearray().pop()
    except IndexError as e:
        error = str(e)
    assert error == 'pop from empty bytearray'

    error = ''
    try:
        bytearray().pop(3)
    except IndexError as e:
        error = str(e)
    assert error == 'pop from empty bytearray'

    # bytes keeps the plain message
    error = ''
    try:
        b'a'[7]
    except IndexError as e:
        error = str(e)
    assert error == 'index out of range'

    assert b.pop(-1) == 97 and b == bytearray()


def test_bytearray_from_non_int_iterable():
    # bytearray(), extend() and slice assignment with an iterable of bool did
    # not compile (1016-C11)
    assert bytearray([True]) == bytearray(b'\x01')
    assert bytearray((False, True)) == bytearray(b'\x00\x01')
    assert bytearray(range(2)) == bytearray(b'\x00\x01')
    b = bytearray(b'ab')
    b.extend([True, False])
    assert b == bytearray(b'ab\x01\x00')
    b[0:1] = [True, True]
    assert b == bytearray(b'\x01\x01b\x01\x00')
    b[::2] = [False, False, False]
    assert b == bytearray(b'\x00\x01\x00\x01\x00')
    b.extend(b)
    assert b == bytearray(b'\x00\x01\x00\x01\x00\x00\x01\x00\x01\x00')
    error = ''
    try:
        bytearray([2.5])
    except TypeError as e:
        error = str(e)
    assert error == "'float' object cannot be interpreted as an integer"
    b = bytearray(b'abc')
    error = ''
    try:
        b.extend([1, 300])
    except ValueError as e:
        error = str(e)
    assert error == 'byte must be in range(0, 256)' and b == bytearray(b'abc')
    # str and bytes elements were parsed as integers (1029-B6)
    error = ''
    try:
        bytearray(['1'])
    except TypeError as e:
        error = str(e)
    assert error == "'str' object cannot be interpreted as an integer"
    b = bytearray(b'xyz')
    error = ''
    try:
        b[0:1] = [b'5', b'6']
    except TypeError as e:
        error = str(e)
    assert error == "'bytes' object cannot be interpreted as an integer"
    assert b == bytearray(b'xyz')
    b = bytearray(b'x')
    error = ''
    try:
        b.extend([b'7'])
    except TypeError as e:
        error = str(e)
    assert error == "'bytes' object cannot be interpreted as an integer"
    assert b == bytearray(b'x')
    error = ''
    try:
        b.extend(['7'])
    except TypeError as e:
        error = str(e)
    assert error == "'str' object cannot be interpreted as an integer"


def test_bytearray_join_single():
    # joining a single element returned that element itself (1030-B4)
    r = bytearray(b'').join([b'x'])
    assert repr(r) == "bytearray(b'x')"
    r[0] = 121
    assert repr(r) == "bytearray(b'y')"
    a = bytearray(b'a')
    s = bytearray(b'-').join([a])
    assert repr(s) == "bytearray(b'a')"
    a[0] = 122
    assert repr(s) == "bytearray(b'a')"


JOIN_BA = bytearray(b'ab')


def join_gen():
    yield JOIN_BA
    JOIN_BA.extend(b'x' * 200)
    yield b'yz'


def join_gen2():
    yield JOIN_BA
    JOIN_BA.clear()
    yield b'q'


def join_gen3():
    yield JOIN_BA
    JOIN_BA.extend(b'ef')
    yield bytearray(b'g')


def test_bytearray_join_resized_during_iteration():
    # an element resized while the iterable was consumed overflowed the result (1031-A1)
    JOIN_BA[:] = b'ab'
    r = b''.join(join_gen())
    assert len(r) == 204
    assert r[-3:] == b'xyz'
    JOIN_BA[:] = b'ab'
    r = b'-'.join(join_gen())
    assert len(r) == 205
    assert r[:3] == b'abx'
    assert r[-4:] == b'x-yz'

    JOIN_BA[:] = b'c'
    assert b''.join(join_gen2()) == b'q'
    JOIN_BA[:] = b'c'
    assert bytearray(b',').join(join_gen2()) == bytearray(b',q')

    JOIN_BA[:] = b'd'
    assert b''.join(join_gen3()) == b'defg'
    JOIN_BA[:] = b'd'
    assert bytearray(b'').join(join_gen3()) == bytearray(b'defg')


def test_bytearray_explicit_dunder_calls():
    # an explicit __setitem__ call was emitted without arguments (1030-C9)
    ba = bytearray(b'abc')
    ba.__setitem__(1, 66)
    assert ba == bytearray(b'aBc')
    ba.__setitem__(-1, 67)
    assert ba == bytearray(b'aBC')
    ba.__delitem__(0)
    assert ba == bytearray(b'BC')
    error = ''
    try:
        ba.__setitem__(2, 68)
    except IndexError as e:
        error = str(e)
    assert error == 'bytearray index out of range'


def test_bytearray_from_str_keywords():
    # keyword encoding/errors must land in their own slots
    assert bytearray('abc', encoding='ascii') == b'abc'
    assert bytearray('h\xffi', 'ascii', errors='ignore') == b'hi'
    assert bytearray('h\xffi', encoding='ascii', errors='replace') == b'h?i'


def test_bytearray_repr_quotes():
    # a bytearray always escapes a single quote (bytes only when it is the quote used)
    assert repr(bytearray(b"'")) == r"""bytearray(b"\'")"""
    assert repr(bytearray(b"a'b")) == r"""bytearray(b"a\'b")"""
    assert repr(bytearray(b'"')) == r"""bytearray(b'"')"""
    assert repr(bytearray(b"'\"")) == r"""bytearray(b'\'"')"""
    assert repr(bytearray(b"\\'")) == r"""bytearray(b"\\\'")"""
    assert repr(bytearray(b"\t'\xff")) == r"""bytearray(b"\t\'\xff")"""
    assert repr(bytearray(b"ab")) == "bytearray(b'ab')"
    ba = bytearray(b"a'b")
    assert str(ba) == r"""bytearray(b"a\'b")"""
    assert '%s|%r' % (ba, ba) == r"""bytearray(b"a\'b")|bytearray(b"a\'b")"""
    assert '{}'.format(ba) == r"""bytearray(b"a\'b")"""
    assert repr([ba]) == r"""[bytearray(b"a\'b")]"""
    assert repr({1: ba}) == r"""{1: bytearray(b"a\'b")}"""
    assert b'%r' % ba == rb"""bytearray(b"a\'b")"""
    # bytes is unchanged
    assert repr(b"a'b") == """b"a'b\""""
    assert repr(bytes(ba)) == repr(b"a'b")
    assert repr(b"'\"") == r"""b'\'"'"""


def test_all():
    test_unchanged_results_are_copies()
    test_index_error_messages()
    test_split_translate_types()
    test_bytearray()
    test_bytearray_clear()
    test_bytearray_resize()
    test_bytearray_append()
    test_bytearray_del()
    test_bytearray_copy()
    test_bytearray_getitem()
    test_bytearray_concat()
    test_bytearray_pop()
    test_bytearray_extend()
    test_bytearray_reverse()
    test_bytearray_remove()
    test_bytearray_addition_assign()
    test_bytearray_insert()
    test_bytearray_insert_out_of_range()
    test_bytearray_hash()
    test_bytearray_slice()
    test_bytearray_extended_slice_size_mismatch_message()
    test_bytearray_slice_assign()
    test_bytearray_misc()
    test_bytearray_out_of_range()
    test_bytearray_mutate_out_of_range()
    test_hex()
    test_bytearray_maketrans()
    test_bytearray_take_bytes()
    test_bytearray_from_non_int_iterable()
    test_bytearray_join_single()
    test_bytearray_join_resized_during_iteration()
    test_bytearray_explicit_dunder_calls()
    test_bytearray_from_str_keywords()
    test_bytearray_repr_quotes()


if __name__ == "__main__":
    test_all()

