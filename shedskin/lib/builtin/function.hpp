/* Copyright 2005-2026 Mark Dufour and contributors; License Expat (See LICENSE) */

#ifdef SS_DECL

/* int */

inline __ss_int __int() { return 0; }
__ss_int __int(str *s, __ss_int base=10);
__ss_int __int(bytes *s, __ss_int base=10);

template<class T> inline __ss_int __int(T t) { return t->__int__(); }
#ifdef __SS_LONG
template<> inline __ss_int __int(__ss_int i) { return i; }
#endif
template<> inline __ss_int __int(int i) { return i; }
template<> inline __ss_int __int(str *s) { return __int(s, 10); }
template<> inline __ss_int __int(__ss_bool b) { return b.value; }
__ss_int __int_float_checked(__ss_float d);
template<> inline __ss_int __int(__ss_float d) {
    /* fast path (false for nan): in range, so the truncating cast is defined.
       the limit is a power of two, so exact as a float */
    const __ss_float limit = std::ldexp((__ss_float)1, (int)(8*sizeof(__ss_int)-1));
    if(d >= -limit && d < limit)
        return (__ss_int)d;
    return __int_float_checked(d);
}

/* float */

inline __ss_float __float() { return 0; }
template<class T> inline __ss_float __float(T t) { return t->__float__(); }
#ifdef __SS_LONG
template<> inline __ss_float __float(__ss_int p) { return (__ss_float)p; }
#endif
template<> inline __ss_float __float(int p) { return p; }
template<> inline __ss_float __float(__ss_bool b) { return b.value; }
template<> inline __ss_float __float(__ss_float d) { return d; }
template<> __ss_float __float(str *s);
template<> __ss_float __float(bytes *s);
bool __float_scan_number(const char *&p, __GC_STRING &clean);

/* str */

template<class T> str *__str(T t) { if (!t) return new str("None"); return t->__str__(); }
template<> str *__str(__ss_float t);
template<> str *__str(long unsigned int t); /* ? */
#ifdef WIN32
template<> str *__str(size_t t); /* ? */
#endif
template<> str *__str(long int t); /* pure None type */
#ifdef __SS_LONG
str *__str(__ss_int t, __ss_int base=10);
#endif
str *__str(int t, int base=10);
str *__str(__ss_bool b);
str *__str(void *);
str *__str();
str *__str(bytes *b, str *encoding, str *errors=0); /* str(bytes, encoding[, errors]) */
inline str *__str(bytes *b, void *, str *errors) { return __str(b, (str *)0, errors); } /* str(bytes, errors=..) */
str *__str_abs(__ss_int t, __ss_int base); /* digits of |t|, no sign */

/* abs */

template<class T> inline T __abs(T t) { return t->__abs__(); }
#ifdef __SS_LONG
template<> inline __ss_int __abs(__ss_int a) { return a<0?-a:a; }
#endif
template<> inline int __abs(int a) { return a<0?-a:a; }
template<> inline __ss_float __abs(__ss_float a) { return std::fabs(a); }
inline int __abs(__ss_bool b) { return b.value; }

/* repr */

template<class T> str *repr(T t) { if (!t) return new str("None"); return t->__repr__(); }
template<> str *repr(__ss_float t);
#ifdef __SS_LONG
template<> str *repr(__ss_int t);
#endif
template<> str *repr(int t);
template<> str *repr(__ss_bool b);
template<> str *repr(void *t);
template<> str *repr(long unsigned int t);
#ifdef WIN32
template<> str *repr(size_t t);
#endif

/* ascii: repr() with non-ASCII code points backslash-escaped */

str *__ascii(str *s);
template<class T> str *ascii(T t) { return __ascii(repr(t)); }

/* len */

template<class T> inline __ss_int len(T x) { return x->__len__(); }
template<class T> inline __ss_int len(list<T> *x) { return (__ss_int)x->units.size(); } /* XXX more general solution? */

/* zip/map with strict=True: argument i (0-based, > 0) is the first one found
   to be shorter or longer than the ones before it */

ValueError *__strict_length_error(const char *name, size_t i, bool shorter);

#else

#ifndef SS_FUNCTION_HPP
#define SS_FUNCTION_HPP

#include "str.hpp"
#include "bytes.hpp"
#include "file.hpp"
#include "math.hpp"
#include "complex.hpp"

/* 'zero' value for type */

template<class T> T __zero() { return 0; }
template<> inline __ss_bool __zero<__ss_bool>() { return False; }
template<> inline complex __zero<complex>() { return mcomplex(0,0); }

/* sum */

template<class A> struct __sumtype1 { typedef A type; };
template<> struct __sumtype1<__ss_bool> { typedef int type; };

template<class A, class B> struct __sumtype2 { typedef A type; };
template<> struct __sumtype2<__ss_bool, __ss_bool> { typedef __ss_int type; };
template<> struct __sumtype2<__ss_bool, __ss_int> { typedef __ss_int type; };
template<> struct __sumtype2<__ss_bool, __ss_float> { typedef __ss_float type; };
template<> struct __sumtype2<__ss_int, __ss_float> { typedef __ss_float type; };

/* elements without a type of their own (void *, as in 'sum([])'): they can only
   be None, which cannot be added, so the result is 0 or the start */
template<> struct __sumtype1<void *> { typedef __ss_int type; };
template<class B> struct __sumtype2<void *, B> { typedef B type; };

/* any element is None, which cannot be added */
template<class U> void __sum_none(U *iter, const char *msg) {
    typename U::for_in_unit e;
    typename U::for_in_loop __3;
    int __2;
    U *__1;
    FOR_IN(e,iter,1,2,3)
        (void)e;
        throw new TypeError(new str(msg));
    END_FOR
}

/* no start: CPython starts from 0, so the first str/bytes element fails on 0 + e */
template<class T> void __sum_check() {
    if constexpr (std::is_same_v<T, str *>)
        throw new TypeError(new str("unsupported operand type(s) for +: 'int' and 'str'"));
    if constexpr (std::is_same_v<T, bytes *>)
        throw new TypeError(new str("unsupported operand type(s) for +: 'int' and 'bytes'"));
}

/* str/bytes start is refused up front */
template<class B> void __sum_start_check() {
    if constexpr (std::is_same_v<B, str *>)
        throw new TypeError(new str("sum() can't sum strings [use ''.join(seq) instead]"));
    if constexpr (std::is_same_v<B, bytes *>)
        throw new TypeError(new str("sum() can't sum bytes [use b''.join(seq) instead]"));
}

template <class U> typename __sumtype1<typename U::for_in_unit>::type __sum(U *iter) {
    __sum_check<typename U::for_in_unit>();
    typename __sumtype1<typename U::for_in_unit>::type result;
    if constexpr (std::is_same_v<U, list<__ss_int> > || std::is_same_v<U, list<__ss_float> >) {
//        result = std::reduce(std::execution::unseq, iter->units.begin(), iter->units.end()); // TODO faster with -O3, slower with -O2 :S
        result = std::reduce(iter->units.begin(), iter->units.end());
    }
    else if constexpr (std::is_same_v<typename U::for_in_unit, void *>) {
        __sum_none(iter, "unsupported operand type(s) for +: 'int' and 'NoneType'");
        result = 0;
    }
    else {
        result = __zero<typename __sumtype1<typename U::for_in_unit>::type>();
        typename U::for_in_unit e;
        typename U::for_in_loop __3;
        int __2;
        U *__1;
        bool first = true;
        FOR_IN(e,iter,1,2,3)
            if(first) {
                result = (typename __sumtype1<typename U::for_in_unit>::type)e;
                first = false;
            }
            else
                result = __add(result, (typename __sumtype1<typename U::for_in_unit>::type)e);
        END_FOR
    }
    return result;
}

template <class U, class B> typename __sumtype2<typename U::for_in_unit,B>::type __sum(U *iter, B b) {
    __sum_start_check<B>();
    if constexpr (std::is_same_v<typename U::for_in_unit, void *>) {
        __sum_none(iter, "unsupported operand type(s) for +: ... and 'NoneType'");
        return b;
    }
    typename __sumtype1<typename U::for_in_unit>::type result1 = __sum(iter);
    return __add((typename __sumtype2<typename U::for_in_unit,B>::type)b, (typename __sumtype2<typename U::for_in_unit,B>::type)result1);
}

/* max, min */

/* the result type of max/min(iterable, default=..): the default can be of a wider
   type than the elements (e.g. 'max(ints, default=0.5)'), or the elements can have
   no type at all ('max([], default=0)') */
template<class U, class D> using __ss_minmax_t = std::conditional_t<
    std::is_same_v<D, __ss_void_struct>, U, __ss_wider_t<U, D>>;

/* max */

template<class A, class B, class D> __ss_minmax_t<typename A::for_in_unit, D> ___max(int, D default_, B (*key)(typename A::for_in_unit), A *iter) {
    typename A::for_in_unit max;
    B maxkey, maxkey2;
    max = __zero<typename A::for_in_unit>(); 
    maxkey = __zero<B>(); 
    maxkey2 = __zero<B>();;
    int first = 1;
    typename A::for_in_unit e;
    typename A::for_in_loop __3;
    int __2;
    A *__1;
    FOR_IN(e,iter,1,2,3)
        if(key) {
            maxkey2 = key(e);
            if(first || __gt(maxkey2, maxkey)) {
                max = e;
                maxkey = maxkey2;
            }
        } else if(first || __gt(e, max))
            max = e;
        if(first)
            first = 0;
    END_FOR
    if(first) {
        if constexpr( std::is_same_v<D, __ss_void_struct> )
            throw new ValueError(new str("max() iterable argument is empty"));
        else
            return default_;
    }
    return __ss_elem<__ss_minmax_t<typename A::for_in_unit, D>>(max);
}

template<class A, class D> __ss_minmax_t<typename A::for_in_unit, D> ___max(int nn, D default_, int, A *iter) { return ___max(nn, default_, (int (*)(typename A::for_in_unit))0, iter); }

template<class T, class B, class D> inline T ___max(int, D default_, B (*key)(T), T a, T b) { B ka = key(a); return __gt(key(b), ka)?b:a; }
template<class T, class D> inline  T ___max(int, D, int, T a, T b) { return __gt(b, a)?b:a; }

template<class T, class B> inline void update_max(T &m, B (*key)(T), T a) {
    if(__gt(key(a),key(m)))
        m=a;
}

template<class T, class B, class D, class ... Args> T ___max(int, D default_, B (*key)(T), T a, T b, T c, Args ... args) {
    T m = a;
    update_max(m, key, b);
    update_max(m, key, c);
    (update_max(m, key, args), ...);
    return m;
}

template<class T> inline void update_max(T &m, int, T a) {
    if(__gt(a,m))
        m=a;
}

template<class T, class D, class ... Args> T ___max(int, D default_, int key, T a, T b, T c, Args ... args) {
    T m = a;
    update_max(m, key, b);
    update_max(m, key, c);
    (update_max(m, key, args), ...);
    return m;
}

/* min */

template<class A, class B, class D> __ss_minmax_t<typename A::for_in_unit, D> ___min(int, D default_, B (*key)(typename A::for_in_unit), A *iter) {
    typename A::for_in_unit min;
    B minkey, minkey2;
    min = __zero<typename A::for_in_unit>();
    minkey = __zero<B>(); 
    minkey2 = __zero<B>();
    int first = 1;
    typename A::for_in_unit e;
    typename A::for_in_loop __3;
    int __2;
    A *__1;
    FOR_IN(e,iter,1,2,3)
        if(key) {
            minkey2 = key(e);
            if(first || __lt(minkey2, minkey)) {
                min = e;
                minkey = minkey2;
            }
        } else if(first || __lt(e, min))
            min = e;
        if(first)
            first = 0;
    END_FOR
    if(first) {
        if constexpr( std::is_same_v<D, __ss_void_struct> )
            throw new ValueError(new str("min() iterable argument is empty"));
        else
            return default_;
    }
    return __ss_elem<__ss_minmax_t<typename A::for_in_unit, D>>(min);
}
//template<class A, class D> typename A::for_in_unit ___min(int nn, D default_, A *iter) { return ___min(nn, default_, (int (*)(typename A::for_in_unit))0, iter); }
template<class A, class D> __ss_minmax_t<typename A::for_in_unit, D> ___min(int nn, D default_, int, A *iter) { return ___min(nn, default_, (int (*)(typename A::for_in_unit))0, iter); }

template<class T, class B, class D> inline T ___min(int, D default_, B (*key)(T), T a, T b) { B ka = key(a); return __lt(key(b), ka)?b:a; }
template<class T, class D> inline  T ___min(int, D, int, T a, T b) { return __lt(b, a)?b:a; }

template<class T, class B> inline void update_min(T &m, B (*key)(T), T a) {
    if(__lt(key(a),key(m)))
        m=a;
}

template<class T, class B, class D, class ... Args> T ___min(int, D default_, B (*key)(T), T a, T b, T c, Args ... args) {
    T m = a;
    update_min(m, key, b);
    update_min(m, key, c);
    (update_min(m, key, args), ...);
    return m;
}

template<class T> inline void update_min(T &m, int, T a) {
    if(__lt(a,m))
        m=a;
}

template<class T, class D, class ... Args> T ___min(int, D default_, int key, T a, T b, T c, Args ... args) {
    T m = a;
    update_min(m, key, b);
    update_min(m, key, c);
    (update_min(m, key, args), ...);
    return m;
}

/* sorted */

template <class U, class V, class W> list<typename U::for_in_unit> *sorted(U *iter, V cmp, W key, __ss_int reverse) {
    typename U::for_in_unit e;
    typename U::for_in_loop __3;
    int __2;
    U *__1;
    list<typename U::for_in_unit> *l = new list<typename U::for_in_unit>();
    FOR_IN(e,iter,1,2,3)
        l->append(e);
    END_FOR
    l->sort(cmp, key, reverse);
    return l;
}

template <class A, class V, class W> list<A> *sorted(list<A> *x, V cmp, W key, __ss_int reverse) {
    list<A> *l = new list<A>(x);
    l->sort(cmp, key, reverse);
    return l;
}

template <class A, class V, class W> list<A> *sorted(tuple2<A,A> *x, V cmp, W key, __ss_int reverse) {
    list<A> *l = new list<A>(x);
    l->sort(cmp, key, reverse);
    return l;
}

template <class V, class W> list<str *> *sorted(str *x, V cmp, W key, __ss_int reverse) {
    list<str *> *l = new list<str *>(x);
    l->sort(cmp, key, reverse);
    return l;
}

/* sorted, as the list type it is inferred to have (e.g. 'r = sorted(ints)',
   'r.append(0.5)'). elements of the same representation (none at all, as for
   an empty list, or instances of a subclass) are sorted as they are and then cast;
   numbers are widened while the new list is built, without an extra copy. a key
   function is compiled for the original elements, so it cannot be used to sort
   widened ones (that would need an extra copy) */

template <class L, class U, class V, class W> L *__ss_sorted(U *iter, V cmp, W key, __ss_int reverse) {
    using T = typename L::for_in_unit;
    using E = std::remove_cvref_t<typename U::for_in_unit>;
    static_assert(__ss_widens_v<E, T>, "sorted: the elements do not fit (e.g. floats into a list of ints)");
    if constexpr (std::is_same_v<E, T>)
        return sorted(iter, cmp, key, reverse);
    else if constexpr (std::is_same_v<E, void *> || __ss_upcastable_v<E, T>)
        return reinterpret_cast<L *>(sorted(iter, cmp, key, reverse));
    else {
        static_assert(std::is_same_v<W, __ss_int>, "sorted: a key function cannot be used for widened elements (e.g. ints sorted into a list of floats)");
        L *l = new L(iter);
        l->sort(cmp, key, reverse);
        return l;
    }
}

/* range */

class __xrange final : public pyseq<__ss_int> {
public:
    __ss_int a, b, s; // TODO remove
    __ss_int start, stop, step;

    __xrange(__ss_int a, __ss_int b, __ss_int s);

    __ss_int count(__ss_int value);
    __ss_int index(__ss_int value);

    __iter<__ss_int> *__iter__();
    __ss_int __len__();
    __ss_int __getitem__(__ss_int i);
    __ss_bool __contains__(__ss_int i);

    __ss_bool __eq__(pyobj *p);
    __ss_int __hash__();

    __xrange *__slice__(__ss_int x, __ss_int l, __ss_int u, __ss_int s);

    str *__repr__();
};

__xrange *range(__ss_int b);
__xrange *range(__ss_int a, __ss_int b, __ss_int s=1);

/* reversed */

template<class A> class __ss_reverse final : public __iter<A> {
public:
    pyseq<A> *p;
    __ss_int i;

    __ss_reverse(pyseq<A> *seq) {
        p = seq;
        i = len(seq);
    }

    A __get_next() {
        if(i>0)
            return p->__getitem__(--i); /* XXX avoid wrap, str spec? */
        this->__stop_iteration = true;
        return __zero<A>();
    }
};

template <class A> __ss_reverse<A> *reversed(pyiter<A> *x) {
    return new __ss_reverse<A>(new list<A>(x));
}
template <class A> __ss_reverse<A> *reversed(pyseq<A> *x) {
    return new __ss_reverse<A>(x);
}
__iter<__ss_int> *reversed(__xrange *x);

/* enumerate */

template<class A> class __enumiter final : public __iter<tuple2<__ss_int, A> *> {
public:
    __iter<A> *p;
    __ss_int i;

    __enumiter(pyiter<A> *it, __ss_int start=0) {
        p = ___iter(it);
        i = start;
    }

    tuple2<__ss_int, A> *__next__() {
        return new tuple2<__ss_int, A>(2, i++, p->__next__());
    }

    inline str *__str__() {
        return new str("<enumerate object>");
    }
};

template <class A> __iter<tuple2<__ss_int, A> *> *enumerate(pyiter<A> *x) {
    return new __enumiter<A>(x);
}

template <class A> __iter<tuple2<__ss_int, A> *> *enumerate(pyiter<A> *x, __ss_int start) {
    return new __enumiter<A>(x, start);
}

/* zip */

/* zip iterators implement __get_next instead of __next__, and advance their
   arguments in the same way, so exhausting them throws no exceptions. as in
   cpython, arguments after the first exhausted one are not advanced. with
   strict=True, if the first argument is exhausted, the others are advanced
   until one is not, which is then 'longer'; if a later one is exhausted, it
   is 'shorter' */

template<class T> inline bool __zip_advance(__iter<T> *iter, T &result) {
    iter->__stop_iteration = false;
    result = iter->__get_next();
    return !iter->__stop_iteration;
}

template<class T, class U> class izipiter final : public __iter<tuple2<T, U> *> {
public:
    bool exhausted;
    __ss_bool strict;

    __iter<T> *first;
    __iter<U> *second;

    izipiter(__ss_bool strict_);
    izipiter(__ss_bool strict_, pyiter<T> *iterable1, pyiter<U> *iterable2);

    tuple2<T, U> *__get_next();

    inline str *__str__() { return new str("<zip object>"); }
};

template<class T, class U> inline izipiter<T, U>::izipiter(__ss_bool strict_) {
    exhausted = true;
    strict = strict_;
    this->__stop_iteration = false;
}
template<class T, class U> inline izipiter<T, U>::izipiter(__ss_bool strict_, pyiter<T> *iterable1, pyiter<U> *iterable2) {
    exhausted = false;
    strict = strict_;
    this->__stop_iteration = false;
    first = iterable1->__iter__();
    second = iterable2->__iter__();
}

template<class T, class U> tuple2<T, U> *izipiter<T, U>::__get_next() {
    if (!this->exhausted) {
        T a;
        U b;

        if (__zip_advance(this->first, a)) {
            if (__zip_advance(this->second, b))
                return new tuple2<T, U>(2, a, b);
            this->exhausted = true;
            if (this->strict)
                throw __strict_length_error("zip", 1, true);
        } else {
            this->exhausted = true;
            if (this->strict && __zip_advance(this->second, b))
                throw __strict_length_error("zip", 1, false);
        }
    }
    this->__stop_iteration = true;
    return NULL;
}

template<class T> class izipiter<T, T> final : public __iter<tuple2<T, T> *> {
public:
    bool exhausted;
    __ss_bool strict;

    __GC_VECTOR(__iter<T> *) iters;

    izipiter(__ss_bool strict_);
    izipiter(__ss_bool strict_, pyiter<T> *iterable);
    izipiter(__ss_bool strict_, pyiter<T> *iterable1, pyiter<T> *iterable2);

    void push_iter(pyiter<T> *iterable);

    tuple2<T, T> *__get_next();

    inline str *__str__() { return new str("<zip object>"); }

};

template<class T> inline izipiter<T, T>::izipiter(__ss_bool strict_) {
    exhausted = true;
    strict = strict_;
    this->__stop_iteration = false;
}
template<class T> inline izipiter<T, T>::izipiter(__ss_bool strict_, pyiter<T> *iterable) {
    exhausted = false;
    strict = strict_;
    this->__stop_iteration = false;
    push_iter(iterable);
}
template<class T> inline izipiter<T, T>::izipiter(__ss_bool strict_, pyiter<T> *iterable1, pyiter<T> *iterable2) {
    exhausted = false;
    strict = strict_;
    this->__stop_iteration = false;
    push_iter(iterable1);
    push_iter(iterable2);
}
template<class T> void izipiter<T, T>::push_iter(pyiter<T> *iterable) {
    this->iters.push_back(iterable->__iter__());
}

template<class T> tuple2<T, T> *izipiter<T, T>::__get_next() {
    if (!this->exhausted) {
        size_t n = this->iters.size();
        size_t i; /* first exhausted argument */

        if(n == 2) {
            T first, second;

            if (!__zip_advance(this->iters[0], first))
                i = 0;
            else if (!__zip_advance(this->iters[1], second))
                i = 1;
            else if constexpr (std::is_same_v<T, __ss_int>) // TODO make __ss_tuple_int do this check
                return __ss_tuple_int(2, first, second);
            else
                return new tuple2<T, T>(2, first, second);

        } else {
            tuple2<T, T> *tuple = new tuple2<T, T>();
            tuple->units.reserve(n);

            T e;
            for (i = 0; i < n; ++i) {
                if (!__zip_advance(this->iters[i], e))
                    break;
                tuple->units.push_back(e);
            }
            if (i == n)
                return tuple;
        }

        this->exhausted = true;
        if (this->strict) {
            if (i > 0)
                throw __strict_length_error("zip", i, true);
            T e;
            for (size_t j = 1; j < n; ++j)
                if (__zip_advance(this->iters[j], e))
                    throw __strict_length_error("zip", j, false);
        }
    }
    this->__stop_iteration = true;
    return NULL;
}

inline izipiter<void*, void*> *__zip(int, __ss_bool strict_) {
    return new izipiter<void*, void*>(strict_);
}
template<class T> inline izipiter<T, T> *__zip(int, __ss_bool strict_, pyiter<T> *iterable1) {
    izipiter<T, T> *iter = new izipiter<T, T>(strict_, iterable1);
    return iter;
}
template<class T, class U> inline izipiter<T, U> *__zip(int, __ss_bool strict_, pyiter<T> *iterable1, pyiter<U> *iterable2) {
    return new izipiter<T, U>(strict_, iterable1, iterable2);
}

/* zip with two arguments of known type: advance each argument with its own
   for_in_* methods, as a for-loop over it would (for lists and tuples: direct
   indexing, checking the current length at each step), instead of allocating
   an iterator and making a virtual call per element */

template<class A, class B> class izipiter2 final : public __iter<tuple2<typename A::for_in_unit, typename B::for_in_unit> *> {
public:
    typedef typename A::for_in_unit TA;
    typedef typename B::for_in_unit TB;

    A *first;
    B *second;
    typename A::for_in_loop loop1;
    typename B::for_in_loop loop2;
    bool exhausted;
    __ss_bool strict;

    izipiter2(__ss_bool strict_, A *iterable1, B *iterable2) {
        this->__stop_iteration = false;
        exhausted = false;
        strict = strict_;
        first = iterable1;
        second = iterable2;
        loop1 = first->for_in_init();
        loop2 = second->for_in_init();
    }

    tuple2<TA, TB> *__get_next() {
        if (!this->exhausted) {
            if (!first->for_in_has_next(loop1)) {
                this->exhausted = true;
                if (this->strict && second->for_in_has_next(loop2))
                    throw __strict_length_error("zip", 1, false);
            } else {
                /* fetch 'a' before advancing 'second': both may share one
                   iterator, e.g. zip(it, it) */
                TA a = first->for_in_next(loop1);
                if (!second->for_in_has_next(loop2)) {
                    this->exhausted = true;
                    if (this->strict)
                        throw __strict_length_error("zip", 1, true);
                } else {
                    TB b = second->for_in_next(loop2);
                    if constexpr (std::is_same_v<TA, __ss_int> && std::is_same_v<TB, __ss_int>)
                        return __ss_tuple_int(2, a, b);
                    else
                        return new tuple2<TA, TB>(2, a, b);
                }
            }
        }
        this->__stop_iteration = true;
        return NULL;
    }

    inline str *__str__() { return new str("<zip object>"); }
};

template<class A, class B> inline izipiter2<A, B> *__zip(int, __ss_bool strict_, A *iterable1, B *iterable2) {
    return new izipiter2<A, B>(strict_, iterable1, iterable2);
}
/* zip with three arguments of known type: as izipiter2. the result is a
   tuple3, or a plain tuple if all element types are the same (as in typestr) */

template<class TA, class TB, class TC> using __zip3_tuple = std::conditional_t<
    std::is_same_v<TA, TB> && std::is_same_v<TA, TC>, tuple2<TA, TA>, tuple3<TA, TB, TC> >;

template<class A, class B, class C> class izipiter3 final : public __iter<__zip3_tuple<typename A::for_in_unit, typename B::for_in_unit, typename C::for_in_unit> *> {
public:
    typedef typename A::for_in_unit TA;
    typedef typename B::for_in_unit TB;
    typedef typename C::for_in_unit TC;
    typedef __zip3_tuple<TA, TB, TC> TR;

    A *first;
    B *second;
    C *third;
    typename A::for_in_loop loop1;
    typename B::for_in_loop loop2;
    typename C::for_in_loop loop3;
    bool exhausted;
    __ss_bool strict;

    izipiter3(__ss_bool strict_, A *iterable1, B *iterable2, C *iterable3) {
        this->__stop_iteration = false;
        exhausted = false;
        strict = strict_;
        first = iterable1;
        second = iterable2;
        third = iterable3;
        loop1 = first->for_in_init();
        loop2 = second->for_in_init();
        loop3 = third->for_in_init();
    }

    TR *__get_next() {
        if (!this->exhausted) {
            if (!first->for_in_has_next(loop1)) {
                this->exhausted = true;
                if (this->strict) {
                    if (second->for_in_has_next(loop2))
                        throw __strict_length_error("zip", 1, false);
                    if (third->for_in_has_next(loop3))
                        throw __strict_length_error("zip", 2, false);
                }
            } else {
                /* fetch each element before advancing the next argument: they
                   may share one iterator, e.g. zip(it, it, it) */
                TA a = first->for_in_next(loop1);
                if (!second->for_in_has_next(loop2)) {
                    this->exhausted = true;
                    if (this->strict)
                        throw __strict_length_error("zip", 1, true);
                } else {
                    TB b = second->for_in_next(loop2);
                    if (!third->for_in_has_next(loop3)) {
                        this->exhausted = true;
                        if (this->strict)
                            throw __strict_length_error("zip", 2, true);
                    } else {
                        TC c = third->for_in_next(loop3);
                        return new TR(3, a, b, c);
                    }
                }
            }
        }
        this->__stop_iteration = true;
        return NULL;
    }

    inline str *__str__() { return new str("<zip object>"); }
};

template<class A, class B, class C> inline izipiter3<A, B, C> *__zip(int, __ss_bool strict_, A *iterable1, B *iterable2, C *iterable3) {
    return new izipiter3<A, B, C>(strict_, iterable1, iterable2, iterable3);
}
template<class T, class ... Args> inline izipiter<T, T> *__zip(int, __ss_bool strict_, pyiter<T> *iterable, pyiter<T> *iterable2, pyiter<T> *iterable3, Args ... args) {
    izipiter<T, T> *iter = new izipiter<T, T>(strict_, iterable);

    iter->push_iter(iterable2);
    iter->push_iter(iterable3);
    (iter->push_iter(reinterpret_cast<pyiter<T> *>(args)), ...);

    return iter;
}

/* next */

template <class A> A next(__iter<A> *iter1, A fillvalue) {
    try {
        return iter1->__next__();
    } catch(StopIteration *) {
        return fillvalue;
    }
}
template <class A> A next(__iter<A> *iter1, void *) { return next(iter1, __zero<A>()); }
template <class A> A next(__iter<A> *iter1) { return iter1->__next__(); }

/* map (1 iter) */

// TODO use variadic template instead?

template <class R, class T1> class imapiter1 final: public __iter <R> {
public:
    bool exhausted;
    __ss_bool strict;

    R (*function) (T1);
    __iter<T1> *iter1;

    imapiter1();
    imapiter1(R (*function) (T1), pyiter < T1 > *iterable1, __ss_bool strict_);
    R __next__();

    inline str *__str__ ()
    {
        return new str("<map object>");
    }
};

template <class R, class T1> inline imapiter1<R, T1>::imapiter1()
{
    this->exhausted = true;
}

template<class R, class T1> inline imapiter1<R, T1>::imapiter1(R (*function_) (T1), pyiter<T1> *iterable1, __ss_bool strict_)
{
    this->exhausted = false;
    this->strict = strict_;
    this->function = function_;
    this->iter1 = iterable1->__iter__ ();
}

template<class R, class T1> R imapiter1<R, T1>::__next__()
{
    if (this->exhausted)
    {
        throw new StopIteration();
    }
    try
    {
        return this->function(this->iter1->__next__ ());
    }
    catch (StopIteration *)
    {
        this->exhausted = true;
        throw;
    }
}

template <class R, class T1> inline imapiter1<R, T1> *map(int, __ss_bool strict_, R (*function_) (T1), pyiter<T1> *iterable1)
{
    return new imapiter1<R, T1>(function_, iterable1, strict_);
}

/* map (2 iters) */

template<class R, class T1, class T2> class imapiter2 final: public __iter<R> {
public:
    bool exhausted;
    __ss_bool strict;

    R (*function) (T1, T2);
    __iter<T1> *iter1;
    __iter<T2> *iter2;

    imapiter2();
    imapiter2(R (*function) (T1, T2), pyiter<T1> *iterable1, pyiter<T2> *iterable2, __ss_bool strict_);

    R __next__();

    inline str *__str__()
    {
        return new str ("<map object>");
    }
};

template<class R, class T1, class T2> inline imapiter2<R, T1, T2>::imapiter2()
{
    this->exhausted = true;
}

template<class R, class T1, class T2> inline imapiter2<R, T1, T2 >::imapiter2(R (*function_) (T1, T2), pyiter<T1> *iterable1, pyiter<T2> *iterable2, __ss_bool strict_)
{
    this->exhausted = false;
    this->strict = strict_;
    this->function = function_;
    this->iter1 = iterable1->__iter__ ();
    this->iter2 = iterable2->__iter__ ();
}

template<class R, class T1, class T2> R imapiter2<R, T1, T2 >::__next__ ()
{
    /* as for zip, arguments after the first exhausted one are not advanced */
    if (!this->exhausted) {
        T1 t1;
        T2 t2;

        if (__zip_advance(this->iter1, t1)) {
            if (__zip_advance(this->iter2, t2))
                return this->function(t1, t2);
            this->exhausted = true;
            if (this->strict)
                throw __strict_length_error("map", 1, true);
        } else {
            this->exhausted = true;
            if (this->strict && __zip_advance(this->iter2, t2))
                throw __strict_length_error("map", 1, false);
        }
    }
    throw new StopIteration();
}

template<class R, class T1, class T2> inline imapiter2<R, T1, T2> *map(int, __ss_bool strict_, R (*function_) (T1, T2), pyiter<T1> *iterable1, pyiter<T2> *iterable2)
{
    return new imapiter2<R, T1, T2>(function_, iterable1, iterable2, strict_);
}

/* map (3 iters) */

template<class R, class T1, class T2, class T3> class imapiter3 final: public __iter<R> {
public:
    bool exhausted;
    __ss_bool strict;

    R (*function) (T1, T2, T3);

    __iter<T1> *iter1;
    __iter<T2> *iter2;
    __iter<T3> *iter3;

    imapiter3();
    imapiter3(R (*function) (T1, T2, T3), pyiter<T1> *iterable1, pyiter<T2> *iterable2, pyiter<T3> *iterable3, __ss_bool strict_);

    R __next__ ();

    inline str *__str__ ()
    {
        return new str ("<map object>");
    }
};

template<class R, class T1, class T2, class T3> inline imapiter3<R, T1, T2, T3>::imapiter3()
{
    this->exhausted = true;
}

template <class R, class T1, class T2, class T3> inline imapiter3<R, T1, T2, T3>::imapiter3(R (*function_) (T1, T2, T3), pyiter<T1> *iterable1, pyiter<T2> *iterable2, pyiter<T3> *iterable3, __ss_bool strict_)
{
    this->exhausted = false;
    this->strict = strict_;

    this->function = function_;
    this->iter1 = iterable1->__iter__ ();
    this->iter2 = iterable2->__iter__ ();
    this->iter3 = iterable3->__iter__ ();
}

template<class R, class T1, class T2, class T3> R imapiter3< R, T1, T2, T3 >::__next__()
{
    /* as for zip, arguments after the first exhausted one are not advanced */
    if (!this->exhausted) {
        T1 t1 = __zero<T1>(); // avoid uninitialized error
        T2 t2 = __zero<T2>();
        T3 t3 = __zero<T3>();

        if (__zip_advance(this->iter1, t1)) {
            if (__zip_advance(this->iter2, t2)) {
                if (__zip_advance(this->iter3, t3))
                    return this->function(t1, t2, t3);
                this->exhausted = true;
                if (this->strict)
                    throw __strict_length_error("map", 2, true);
            } else {
                this->exhausted = true;
                if (this->strict)
                    throw __strict_length_error("map", 1, true);
            }
        } else {
            this->exhausted = true;
            if (this->strict) {
                if (__zip_advance(this->iter2, t2))
                    throw __strict_length_error("map", 1, false);
                if (__zip_advance(this->iter3, t3))
                    throw __strict_length_error("map", 2, false);
            }
        }
    }
    throw new StopIteration();
}

template<class R, class T1, class T2, class T3> inline imapiter3<R, T1, T2, T3> *map(int, __ss_bool strict_, R (*function_) (T1, T2, T3), pyiter<T1> *iterable1, pyiter<T2> *iterable2, pyiter<T3> *iterable3)
{
    return new imapiter3 < R, T1, T2, T3 > (function_, iterable1, iterable2, iterable3, strict_);
}

/* filter */

template<class T> static __ss_bool _identity(T value) {
    return ___bool(value);
}

template<class T, class B> class ifilteriter final : public __iter<T> {
public:
    B (*predicate)(T);
    __iter<T> *iter;

    ifilteriter();
    ifilteriter(B (*predicate_)(T), pyiter<T> *iterable);

    T __next__();

    inline str *__str__() {
        return new str("<filter object>");
    }

};

template<class T, class B> inline ifilteriter<T, B>::ifilteriter() {}
template<class T, class B> inline ifilteriter<T, B>::ifilteriter(B (*predicate_)(T), pyiter<T> *iterable) {
    predicate = predicate_;
    iter = iterable->__iter__();
}

template<class T, class B> T ifilteriter<T, B>::__next__() {
    for (; ; ) {
        const T& value = this->iter->__next__();
        if (___bool(this->predicate(value))) {
            return value;
        }
    }

 //   assert(false && "unreachable");
}

template<class T, class B> inline ifilteriter<T, B> *filter(B (*predicate_)(T), pyiter<T> *iterable) {
    return new ifilteriter<T, B>(predicate_, iterable);
}
template<class T> inline ifilteriter<T, __ss_bool> *filter(void * /* null */, pyiter<T> *iterable) {
    return new ifilteriter<T, __ss_bool>(_identity, iterable);
}


/* any */

template<class A> __ss_bool any(A *iter) {
    typename A::for_in_unit e;
    typename A::for_in_loop __3;
    int __2;
    A *__1;
    FOR_IN(e,iter,1,2,3)
        if(___bool(e))
            return True;
    END_FOR
    return False;
}

/* all */

template<class A> __ss_bool all(A *iter) {
    typename A::for_in_unit e;
    typename A::for_in_loop __3;
    int __2;
    A *__1;
    FOR_IN(e,iter,1,2,3)
        if(!___bool(e))
            return False;
    END_FOR
    return True;
}

/* ord */

static void __throw_ord_exc(size_t s) { /* improve inlining */
    throw new TypeError(__add_strs(3, new str("ord() expected a character, but string of length "), __str(s), new str(" found")));
}

inline __ss_int ord(str *s) {
    size_t len = s->unit.size();
    if(len != 1)
        __throw_ord_exc(len);
    return (__ss_int)s->unit[0];
}

inline __ss_int ord(bytes *s) {
    size_t len = s->unit.size();
    if(len != 1)
        __throw_ord_exc(len);
    return (unsigned char)s->unit[0];
}

/* bin */

template<class T> str *bin(T t) {
    return bin(t->__index__());
}

template<> inline str *bin(__ss_int i) {
    if(i<0)
        return (new str("-0b"))->__add__(__str_abs(i, (__ss_int)2));
    else
        return (new str("0b"))->__add__(__str_abs(i, (__ss_int)2));
}

template<>
inline str *bin(__ss_bool i) {
    return bin((__ss_int)i.value);
}

/* chr */

static void __throw_chr_out_of_range() { /* improve inlining */
    throw new ValueError(new str("chr() arg not in range(0x110000)"));
}

template<class T> str *chr(T t) {
    return chr(t->__index__());
}

template<>
inline str *chr(__ss_int i) {
    if(i < 0 || i > 0x10ffff)
        __throw_chr_out_of_range();
    return __char_str((__ss_char)i);
}

template<>
inline str *chr(__ss_bool i) {
    return chr((__ss_int)i.value);
}

/* hex */

template<class T> str *hex(T t) {
    return hex(t->__index__());
}

template<> inline str *hex(__ss_int i) {
    if(i<0)
        return (new str("-0x"))->__add__(__str_abs(i, (__ss_int)16));
    else
        return (new str("0x"))->__add__(__str_abs(i, (__ss_int)16));
}

template<> inline str *hex(__ss_bool i) {
    return hex((__ss_int)i.value);
}

/* oct */

template<class T> str *oct(T t) {
    return oct(t->__index__());
}

template<> inline str *oct(__ss_int i) {
    if(i<0)
        return (new str("-0o"))->__add__(__str_abs(i, (__ss_int)8));
    else
        return (new str("0o"))->__add__(__str_abs(i, (__ss_int)8));
}

template<> inline str *oct(__ss_bool i) {
    return oct((__ss_int)i.value);
}

/* id */

template <class T> __ss_int id(T t) { 
    return (__ss_int)(intptr_t)t;
}
template <> __ss_int id(__ss_int);
template <> __ss_int id(__ss_float);
template <> __ss_int id(__ss_bool);

/* type */

template<class T> class_ *__type(T t) { return t->__class__; }
template<> class_ *__type(int i);
#ifdef __SS_LONG
template<> class_ *__type(__ss_int i);
#endif
template<> class_ *__type(__ss_float d);

/* print .., */

template<class T> void __print_elem(str *result, T t, size_t &count, str *separator) {
    result->unit += __str(t)->unit;
    count--;
    if(count != 0)
        result->unit += separator->unit;
}

bool __ss_stdout_line_buffering(); /* (sys.stdout is a terminal, see file.hpp) */
bool __ss_stdout_closed(); /* (sys.stdout.close() was called) */
file *__ss_print_target(); /* (an assigned sys.stdout) */

template<class ... Args> void *print_(int, __ss_bool flush, file *f, str *end, str *separator, Args ... args) {
    str *s = new str();
    size_t count = sizeof...(args);
    (void)count; // unused when Args is empty (e.g. print_() with no arguments)
    if(!separator)
        separator = sp;

    (__print_elem(s, args, count, separator), ...);

    if(!end)
        end = nl;

    if(!f)
        f = __ss_print_target();
    if(f) {
        f->write(s);
        f->write(end);
        if(flush)
            f->flush();
    }
    else {
        /* (sys.stdout.close() fclose()s stdout: as CPython, a ValueError) */
        if(__ss_stdout_closed())
            throw new ValueError(new str("I/O operation on closed file."));
        /* utf-8 at the boundary. a failed write raises (e.g. BrokenPipeError
           when piped into 'head'), instead of silently carrying on */
        __GC_BYTES b = __to_utf8_se(s);
        if(fwrite(b.data(), 1, b.size(), stdout) != b.size())
            __throw_oserror();
        b = __to_utf8_se(end);
        if(fwrite(b.data(), 1, b.size(), stdout) != b.size())
            __throw_oserror();
        /* as CPython: line buffering flushes after a '\n' or a '\r' */
        if(!flush && __ss_stdout_line_buffering())
            flush = __mbool(s->unit.find_first_of(U"\n\r") != std::string::npos || end->unit.find_first_of(U"\n\r") != std::string::npos);
        if(flush and fflush(stdout) != 0)
            __throw_oserror();
    }
    return NULL;
}

template <class ... Args> void *print(Args ... args) {
    return print_(0, False, NULL, NULL, NULL, args...);
}

/* isinstance */

__ss_bool isinstance(pyobj *p, class_ *cl);

/* round */

/* nearest integer, ties to even: the one tie-breaking rule behind round(x)
   and round(i, -n) (std::nearbyint would do, but depends on the current
   floating point rounding mode) */
inline __ss_float __round_half_even(__ss_float x) {
    __ss_float f = std::floor(x);
    __ss_float diff = x - f;
    if (diff < 0.5) return f;
    if (diff > 0.5) return f + 1.0;
    return (std::fmod(f, 2.0) == 0.0) ? f : (f + 1.0);
}

inline __ss_int ___round(__ss_float x) {
    return __int(__round_half_even(x)); /* raises for inf/nan/out of range */
}

/* round(a, n) needs to match CPython's semantics: it rounds the *exact*
 * binary value of `a` to the nearest multiple of 10**-n, with ties going
 * to even. Doing this via `pow(10, n) * a` (the previous implementation)
 * first introduces its own floating point rounding error and then rounds
 * *that* value, which gives wrong answers for very common inputs, e.g.
 * round(2.675, 2) should be 2.67 (2.675 is actually stored as
 * 2.67499999999999982...) but the multiply/divide approach produces 2.68.
 * Similarly round(0.5, 0), round(1.25, 1), round(25.0, -1), etc. were
 * rounding half-away-from-zero instead of half-to-even.
 *
 * To avoid reintroducing binary rounding error, we instead get a
 * high-precision *decimal* expansion of the exact value of `a` (via
 * snprintf, which glibc computes exactly) and round that decimal string
 * at the requested digit, using round-half-to-even on exact ties only.
 */
static inline __ss_float __decimal_round(__ss_float a, int n) {
    if (std::isnan(a) || std::isinf(a) || a == 0.0)
        return a;

    const int ndig = 60; /* far more than enough for any realistic n */
    bool neg = std::signbit(a);
    __ss_float x = std::fabs(a);

    char buf[128];
    snprintf(buf, sizeof(buf), "%.*e", ndig - 1, (double)x);

    std::string s(buf);
    size_t epos = s.find('e');
    std::string mant = s.substr(0, epos);
    int e = atoi(s.c_str() + epos + 1);

    std::string digits;
    for (char c : mant)
        if (c != '.')
            digits.push_back(c);

    int keep = e + n; /* index of the last digit to keep */
    std::string result_digits;
    int result_e;

    if (keep < -1) {
        return neg ? -0.0 : 0.0;
    } else if (keep == -1) {
        char d0 = digits[0];
        bool rest_nonzero = false;
        for (size_t i = 1; i < digits.size(); i++)
            if (digits[i] != '0') { rest_nonzero = true; break; }

        bool round_up = (d0 > '5') || (d0 == '5' && rest_nonzero);
        /* exact tie (d0=='5', nothing after) rounds to even, i.e. down to 0 */
        if (!round_up)
            return neg ? -0.0 : 0.0;

        __ss_float val = (__ss_float)std::pow(10.0, (double)(-n));
        return neg ? -val : val;
    } else {
        if ((size_t)keep >= digits.size() - 1) {
            result_digits = digits.substr(0, keep + 1);
            result_e = e;
        } else {
            std::string kept = digits.substr(0, keep + 1);
            char first_dropped = digits[keep + 1];
            bool rest_nonzero = false;
            for (size_t i = keep + 2; i < digits.size(); i++)
                if (digits[i] != '0') { rest_nonzero = true; break; }

            bool round_up;
            if (first_dropped > '5')
                round_up = true;
            else if (first_dropped < '5')
                round_up = false;
            else if (rest_nonzero)
                round_up = true;
            else /* exact tie */
                round_up = ((kept.back() - '0') % 2) != 0;

            if (round_up) {
                int i = (int)kept.size() - 1;
                while (i >= 0) {
                    if (kept[i] == '9') { kept[i] = '0'; i--; }
                    else { kept[i]++; break; }
                }
                if (i < 0) { kept = "1" + kept; e++; }
            }
            result_digits = kept;
            result_e = e;
        }

        std::string valstr;
        valstr += result_digits[0];
        valstr += '.';
        valstr += (result_digits.size() > 1) ? result_digits.substr(1) : "0";
        valstr += 'e';
        valstr += std::to_string(result_e);

        __ss_float val = (__ss_float)strtod(valstr.c_str(), NULL);
        if (std::isinf(val)) /* e.g. round(1.7976931348623157e308, -308) */
            throw new OverflowError(new str("rounded value too large to represent"));
        return neg ? -val : val;
    }
}

inline __ss_float ___round(__ss_float a, int n) {
    return __decimal_round(a, n);
}

/* round(i, -n): exact integer arithmetic (going through a double loses
   precision beyond 2**53, e.g. round(2**60+7, -1) came out wrong) */
inline __ss_int ___round(__ss_int a, int n) {
    if (n >= 0) return a;  // int has no fractional digits to round

    __ss_int p = 1;
    for (int k = 0; k < -n; k++) {
        if (p > std::numeric_limits<__ss_int>::max() / 10)
            return 0; /* 10**-n out of range: |a| is less than half of it */
        p *= 10;
    }
    __ss_int q = a / p;
    __ss_int r = a - q * p;
    if (r < 0) { q -= 1; r += p; } /* floor division, 0 <= r < p */
    if (r > p - r || (r == p - r && (q & 1)))
        q += 1; /* ties to even */
    return q * p;
}

/* input */

str *input(str *msg = 0);

/* in range */

inline __ss_bool __ss_in_range(__ss_int i, __ss_int a, __ss_int b, __ss_int s=1) {
    if(s > 0 and (i < a or i >= b))
        return False;
    else if(s < 0 and (i > a or i <= b))
        return False;
    /* i-a can exceed the signed range (e.g. range(-2**63, 2**63-1)) */
    else if(__ss_magnitude_diff(i, a) % __ss_magnitude(s) != 0)
        return False;

    return True;
}

inline __ss_bool __ss_in_range(__ss_int i, __ss_int a) {
    return __ss_in_range(i, 0, a);
}

/* range_len */

__ss_uint range_ulen(__ss_int lo, __ss_int hi, __ss_int step);
__ss_int range_len(__ss_int lo, __ss_int hi, __ss_int step);

/* next value of a range loop counter i, which is still in range(.., u, s).
 * stepping past the last value could overflow (and then never reach u, as
 * in range(2**63-3, 2**63-1, 2)), so stop at u instead. a step of 1 or -1
 * cannot overflow here, so a constant step keeps the plain increment */
inline __ss_int __ss_range_next(__ss_int i, __ss_int u, __ss_int s) {
    if(s == 1 || s == -1 || __ss_magnitude_diff(u, i) > __ss_magnitude(s))
        return i + s;
    return u;
}

#endif
#endif
