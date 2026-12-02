/* Copyright 2005-2024 Mark Dufour and contributors; License Expat (See LICENSE) */

#ifndef SS_DICT_HPP
#define SS_DICT_HPP

template<class K, class V> struct dict_looper {
    typename __GC_DICT<K, V>::iterator it;
};

template <class K, class V> class __dictiterkeys final : public __iter<K> {
public:
    dict<K,V> *p;
    typename __GC_DICT<K, V>::iterator it;

    __dictiterkeys(dict<K, V> *p);
    K __next__();

    str *__repr__();
    inline str *__str__() { return __repr__(); }
    inline __ss_int __len__() { return p->__len__(); } /* view is live: reflects the dict's current size */
};

template <class K, class V> class __dictitervalues final : public __iter<V> {
public:
    dict<K,V> *p;
    typename __GC_DICT<K, V>::iterator it;

    __dictitervalues(dict<K, V> *p);
    V __next__();

    str *__repr__();
    inline str *__str__() { return __repr__(); }
    inline __ss_int __len__() { return p->__len__(); } /* view is live: reflects the dict's current size */
};

template <class K, class V> class __dictiteritems final : public __iter<tuple2<K, V> *> {
public:
    dict<K,V> *p;
    typename __GC_DICT<K, V>::iterator it;

    __dictiteritems(dict<K, V> *p);
    tuple2<K, V> *__next__();

    str *__repr__();
    inline str *__str__() { return __repr__(); }
    inline __ss_int __len__() { return p->__len__(); } /* view is live: reflects the dict's current size */
};

template <class K, class V> class dict : public pyiter<K> {
public:
    __GC_DICT<K,V> gcd;

    dict();
    template<class ... Args> dict(int count, Args ... args);
    template<class U> dict(U *other);
    dict(dict<K, V> *p);

    void *__setitem__(K k, V v);
    V __getitem__(K k);
    template<class U> requires (!std::is_convertible_v<U, K> && !std::is_arithmetic_v<U>) V __getitem__(U k);
    virtual V __missing__(K k);
    virtual void *__delitem__(K k);
    __ss_int __len__() final;
    str *__repr__();
    __ss_bool has_key(K k);
    __ss_bool __contains__(K key) final;
    template<class U> requires (!std::is_convertible_v<U, K> && !std::is_arithmetic_v<U>) __ss_bool __contains__(U key);
    void *clear();
    virtual dict<K,V> *copy();
    V get(K k);
    V get(K k, V v);
    V pop(K k);
    V pop(K k, V v);
    tuple2<K, V> *popitem();
    template <class U> void *update(U *other);

    /* non-templated hooks behind update() and |= with a mapping argument,
       so they dispatch on the dynamic type of an abstractly typed dict */
    virtual void *__update_dict__(dict<K,V> *other);
    virtual void *__ior_dict__(dict<K,V> *other);
    virtual dict<K,V> *__or_dict__(dict<K,V> *other);
    virtual dict<K,V> *__ror_dict__(dict<K,V> *other);

    __ss_bool __gt__(pyobj *p);
    __ss_bool __lt__(pyobj *p);
    __ss_bool __ge__(pyobj *p);
    __ss_bool __le__(pyobj *p);

    __ss_bool __eq__(pyobj *p);

    virtual __ss_bool __gt__(dict<K,V> *s);
    virtual __ss_bool __lt__(dict<K,V> *s);
    virtual __ss_bool __ge__(dict<K,V> *s);
    virtual __ss_bool __le__(dict<K,V> *s);

    dict<K,V> *__or__(dict<K,V> *s);
    template <class K2, class V2> requires (!std::is_same_v<dict<K2, V2>, dict<K, V>>)
        dict<__ss_wider_t<K, K2>, __ss_wider_t<V, V2>> *__or__(dict<K2, V2> *s);
    template <class U> dict<K,V> *__ior__(U *other);

    V setdefault(K k, V v=0);

    __dictiterkeys<K, V> *__iter__() { return new __dictiterkeys<K,V>(this);}
    __dictiterkeys<K, V> *keys() { return new __dictiterkeys<K,V>(this);}
    __dictitervalues<K, V> *values() { return new __dictitervalues<K,V>(this);}
    __dictiteritems<K, V> *items() { return new __dictiteritems<K,V>(this);}

    dict<K, V> *__deepcopy__(dict<void *, pyobj *> *memo);
    dict<K, V> *__copy__();

    void *__addtoitem__(K k, V v);

    __ss_int __hash__();

    /* iteration */

    typedef K for_in_unit;
    typedef dict_looper<K,V> for_in_loop;

    inline dict_looper<K,V> for_in_init() {
        dict_looper<K,V> l;
        l.it = gcd.begin();
        return l;
    }

    inline bool for_in_has_next(dict_looper<K,V> &l) {
        return l.it != gcd.end();
    }

    inline K for_in_next(dict_looper<K,V> &l) {
        return (*(l.it++)).first;
    }

#ifdef __SS_BIND
    dict(PyObject *);
    PyObject *__to_py__();
#endif
};

template <class K, class V> class frozendict final : public dict<K, V> {
public:
    __ss_int hash;

    frozendict();
    template<class U> frozendict(U *other);
    frozendict(dict<K, V> *p);

    str *__repr__();

    __ss_int __hash__();

    frozendict<K,V> *copy();

    frozendict<K,V> *__or__(dict<K,V> *s);
    dict<K,V> *__or_dict__(dict<K,V> *s) { return __or__(s); }
    template <class U> frozendict<K,V> *__ior__(U *other);
};

/* whether U is any kind of dict (including defaultdict, Counter..) */
template<class U> inline constexpr bool __ss_is_dict = is_base_of_template<dict>::value<U>;

/* pass a mapping argument as a dict<K, V>: as-is when it already is one,
   or else as a copy with converted keys/values, e.g. the {1: 2} in
   'd = dict({1: 2}); d[2] = 0.5', for a dict of floats */
template<class K, class V, class U> static inline dict<K, V> *__ss_as_dict(U *other) {
    if constexpr (std::is_base_of_v<dict<K, V>, U>)
        return other;
    else {
        dict<K, V> *d = new dict<K, V>();
        for (const auto& [key, value] : other->gcd)
            d->gcd[__ss_elem<K>(key)] = __ss_elem<V>(value);
        return d;
    }
}

template<class K, class V, class U> static inline void __add_to_dict(dict<K, V> *d, U *iter) {
    __iter<typename U::for_in_unit> *it = ___iter(iter);
    typename U::for_in_unit a, b;
    a = it->__next__();
    b = it->__next__();
    d->__setitem__(a, b);
}

/* a pair of the key and value type, or of subclasses of them (as in 'dict([(B(), 1)])' for a dict<A *, ..>) */
template<class K, class V, class K2, class V2> requires (__ss_upcastable_v<K2, K> && __ss_upcastable_v<V2, V>)
static inline void __add_to_dict(dict<K, V> *d, tuple2<K2, V2> *t) {
    d->__setitem__(__ss_elem<K>(t->__getfirst__()), __ss_elem<V>(t->__getsecond__()));
}

template<class K, class V> dict<K,V>::dict() {
    this->__class__ = cl_dict;
}

template<class K, class V> template<class ... Args> dict<K, V>::dict(int, Args ... args)  {
    this->__class__ = cl_dict;

    (__add_to_dict(this, args), ...);
}

template<class K, class V> template<class U> dict<K, V>::dict(U *other) {
    this->__class__ = cl_dict;

    this->update(other);
}

template<class K, class V> dict<K, V>::dict(dict<K, V> *p)  {
    this->__class__ = cl_dict;

    this->gcd = p->gcd;
}

#ifdef __SS_BIND
template<class K, class V> dict<K, V>::dict(PyObject *p) {
    if(!PyDict_Check(p))
        throw new TypeError(new str("error in conversion to Shed Skin (dictionary expected)"));

    this->__class__ = cl_dict;
    PyObject *key, *value;

    PyObject *iter = PyObject_GetIter(p);
    while ((key = PyIter_Next(iter))) {
        value = PyDict_GetItem(p, key);
        __setitem__(__to_ss<K>(key), __to_ss<V>(value));
        Py_DECREF(key);
    }
    Py_DECREF(iter);
}

template<class K, class V> PyObject *dict<K, V>::__to_py__() {
   PyObject *p = PyDict_New();

   for (const auto& [key, value] : gcd) {
       PyObject *pkey = __to_py(key);
       PyObject *pvalue = __to_py(value);
       PyDict_SetItem(p, pkey, pvalue);
       Py_DECREF(pkey);
       Py_DECREF(pvalue);
   }

   return p;
}
#endif

template<class K, class V> __ss_bool dict<K,V>::__eq__(pyobj *p) {
    dict<K,V> *b = (dict<K,V> *)p;

    if(b->__len__() != this->__len__())
        return False;

    // TODO why can't we just use unordered_map operator==
    typename __GC_DICT<K, V>::iterator it;

    for (const auto& [key, value] : gcd) {
        it = b->gcd.find(key);
        if(it == b->gcd.end())
            return False;
        else if(!__eq_id(value, (*it).second)) /* not __ne: python compares values with == */
            return False;
    }

    return True;
}

/* comparing dicts of different key/value types (e.g. ints and floats): as dicts of the wider ones */
#define __SS_DICT_CMP(op) \
template<class K, class V, class K2, class V2> requires (!std::is_same_v<dict<K, V>, dict<K2, V2>>) \
inline __ss_bool op(dict<K, V> *a, dict<K2, V2> *b) { \
    static_assert(__ss_compatible_v<K, K2> && __ss_compatible_v<V, V2>, \
        "dict comparison: key or value types cannot be converted to each other"); \
    using WK = __ss_wider_t<K, K2>; \
    using WV = __ss_wider_t<V, V2>; \
    return op(a ? __ss_as_dict<WK, WV>(a) : NULL, b ? __ss_as_dict<WK, WV>(b) : NULL); \
}
__SS_DICT_CMP(__eq)
__SS_DICT_CMP(__ne)
#undef __SS_DICT_CMP

/* suppress -Wvirtual-overloaded warnings TODO better to always use pyobj *? */
template<class K, class V> __ss_bool dict<K,V>::__lt__(pyobj *) { return False; }
template<class K, class V> __ss_bool dict<K,V>::__gt__(pyobj *) { return False; }
template<class K, class V> __ss_bool dict<K,V>::__ge__(pyobj *) { return False; }
template<class K, class V> __ss_bool dict<K,V>::__le__(pyobj *) { return False; }

template<class K, class V> __ss_bool dict<K,V>::__ge__(dict<K,V> *) {
    throw new NotImplementedError();
}

template<class K, class V> __ss_bool dict<K,V>::__le__(dict<K,V> *) {
    throw new NotImplementedError();
}

template<class K, class V> __ss_bool dict<K,V>::__lt__(dict<K,V> *) {
    throw new NotImplementedError();
}

template<class K, class V> __ss_bool dict<K,V>::__gt__(dict<K,V> *) {
    throw new NotImplementedError();
}

template <class K, class V> void *dict<K,V>::__setitem__(K key, V value)
{
    gcd[key] = value;
    return NULL;
}

template<class T> T __none() { return NULL; }
template<> int __none();
template<> __ss_float __none();
template<> __ss_bool __none();

/* as in CPython, subclasses (defaultdict, Counter) customize missing keys
   via __missing__, so only a failed lookup pays for the virtual call */
template <class K, class V> V dict<K,V>::__getitem__(K key) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        return __missing__(key);
    else
        return (*it).second;
}

/* a key of another type: see list<T>::__contains__ */
template <class K, class V> template<class U> requires (!std::is_convertible_v<U, K> && !std::is_arithmetic_v<U>) V dict<K,V>::__getitem__(U key) {
    return __getitem__(__ss_key<K>(key));
}

template <class K, class V> V dict<K,V>::__missing__(K key) {
    throw __key_error(key);
}

template<class K, class V> void *dict<K,V>::__addtoitem__(K key, V value) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        gcd[key] = __add(__missing__(key), value);
    else
        (*it).second = __add((*it).second, value);

    return NULL;
}

template <class K, class V> V dict<K,V>::get(K key) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        return __none<V>();
    else
        return (*it).second;
}

template <class K, class V> V dict<K,V>::get(K key, V d) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        return d;
    else
        return (*it).second;
}

template <class K, class V> V dict<K,V>::setdefault(K key, V value)
{
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end()) {
        gcd[key] = value;
        return value;
    } else {
        return (*it).second;
    }
}

template <class K, class V> void *dict<K,V>::__delitem__(K key) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        throw __key_error(key);
    else
        gcd.erase(it);

    return NULL;
}

template<class K, class V> V dict<K,V>::pop(K key) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        throw __key_error(key);
    else {
        V v = (*it).second;
        gcd.erase(it);
        return v;
    }
}

template<class K, class V> V dict<K,V>::pop(K key, V value) {
    typename __GC_DICT<K, V>::iterator it = gcd.find(key);
    if (it == gcd.end())
        return value;
    else {
        V v = (*it).second;
        gcd.erase(it);
        return v;
    }
}

template<class K, class V> tuple2<K,V> *dict<K,V>::popitem() {
    typename __GC_DICT<K, V>::iterator it = gcd.begin();
    if(it == gcd.end())
        throw new KeyError(new str("popitem(): dictionary is empty"));
    else {
        tuple2<K,V> *t = new tuple2<K,V>(2, (*it).first, (*it).second);
        gcd.erase(it);
        return t;
    }
}

template<class K, class V> str *dict<K,V>::__repr__() {
    str *r = new str("{");
    __ss_int i = __len__();

    for (const auto& [key, value] : gcd) {
        r->unit += repr(key)->unit;
        *r += ": ";
        r->unit += repr(value)->unit;
        if(--i > 0)
            *r += ", ";
    }

    *r += "}";
    return r;
}

template<class K, class V> __ss_int dict<K,V>::__len__() {
    return (__ss_int)gcd.size();
}

template <class K, class V> inline __ss_bool dict<K,V>::__contains__(K key) {
    return __mbool(gcd.find(key) != gcd.end());
}


template <class K, class V> template<class U> requires (!std::is_convertible_v<U, K> && !std::is_arithmetic_v<U>) __ss_bool dict<K,V>::__contains__(U key) {
    return __contains__(__ss_key<K>(key));
}

template <class K, class V> __ss_bool dict<K,V>::has_key(K key) {
    return __contains__(key);
}

template <class K, class V> void *dict<K,V>::clear()
{
    gcd.clear();
    return NULL;
}

template<class K, class V> dict<K,V> *dict<K,V>::copy() {
    dict<K,V> *c = new dict<K,V>;
    c->gcd = gcd;
    return c;
}

template<class K, class V> dict<K,V> *dict<K,V>::__or__(dict<K,V> *other) {
    return __or_dict__(other);
}

/* other key/value types: the result has the wider ones (e.g. a dict of ints | one of floats) */
template<class K, class V> template <class K2, class V2> requires (!std::is_same_v<dict<K2, V2>, dict<K, V>>)
dict<__ss_wider_t<K, K2>, __ss_wider_t<V, V2>> *dict<K,V>::__or__(dict<K2, V2> *other) {
    static_assert(__ss_compatible_v<K, K2> && __ss_compatible_v<V, V2>,
        "dict.__or__: key or value types cannot be converted to each other");
    using WK = __ss_wider_t<K, K2>;
    using WV = __ss_wider_t<V, V2>;
    return __ss_as_dict<WK, WV>(this)->__or__(__ss_as_dict<WK, WV>(other));
}

/* hooks behind |, dispatching on the dynamic types of both operands:
   defaultdict, Counter and frozendict override __or_dict__, and as in CPython
   a defaultdict on the right takes over via __ror_dict__ (NULL: not handled) */
template<class K, class V> dict<K,V> *dict<K,V>::__or_dict__(dict<K,V> *other) {
    if(dict<K,V> *result = other->__ror_dict__(this))
        return result;
    dict<K,V> *result = copy();
    result->dict<K,V>::__update_dict__(other);
    return result;
}

template<class K, class V> dict<K,V> *dict<K,V>::__ror_dict__(dict<K,V> *) {
    return NULL;
}

template <class K, class V> template<class U> dict<K,V> *dict<K,V>::__ior__(U *other) {
    if constexpr (__ss_is_dict<U>)
        __ior_dict__(__ss_as_dict<K, V>(other));
    else
        update(other);
    return this;
}

template <class K, class V> void *dict<K,V>::__update_dict__(dict<K,V> *other) {
    if (gcd.empty()) /* e.g. 'dict(d)' or 'defaultdict(int, d)': copy at once, instead of growing key by key */
        gcd = other->gcd;
    else
        for (const auto& [key, value] : other->gcd)
            gcd[key] = value;
    return NULL;
}

template <class K, class V> void *dict<K,V>::__ior_dict__(dict<K,V> *other) {
    return dict<K,V>::__update_dict__(other);
}

template <class K, class V> template<class U> void *dict<K,V>::update(U *other) {
    if constexpr (__ss_is_dict<U>) {
        __update_dict__(__ss_as_dict<K, V>(other));
    } else {
        typename U::for_in_unit e;
        typename U::for_in_loop __3;
        int __2;
        U *__1;
        FOR_IN(e,other,1,2,3)
            __add_to_dict(this, e);
        END_FOR
    }
    return NULL;
}

/* dictiterkeys/values/items */

template<class K, class V> __dictiterkeys<K, V>::__dictiterkeys(dict<K,V> *d) {
    this->p = d;
    this->it = d->gcd.begin();
}

template<class K, class V> K __dictiterkeys<K, V>::__next__() {
    if(it == p->gcd.end())
        __throw_stop_iteration();

    return (*it++).first;
}

template<class K, class V> __dictitervalues<K, V>::__dictitervalues(dict<K,V> *d) {
    this->p = d;
    this->it = d->gcd.begin();
}

template<class K, class V> V __dictitervalues<K, V>::__next__() {
    if(it == p->gcd.end())
        __throw_stop_iteration();

    return (*it++).second;
}

template<class K, class V> __dictiteritems<K, V>::__dictiteritems(dict<K,V> *d) {
    this->p = d;
    this->it = d->gcd.begin();
}

template<class K, class V> tuple2<K, V> *__dictiteritems<K, V>::__next__() {
    if(it == p->gcd.end())
        __throw_stop_iteration();

    tuple2<K, V> *t = new tuple2<K, V>(2, (*it).first, (*it).second);
    it++;
    return t;
}

/* repr of a view: its contents, as CPython (dict_keys([..]), dict_values([..]), dict_items([(.., ..), ..])) */

template<class K, class V> str *__dictiterkeys<K, V>::__repr__() {
    str *r = new str("dict_keys([");
    __ss_int i = p->__len__();

    for (const auto& [key, value] : p->gcd) {
        r->unit += repr(key)->unit;
        if(--i > 0)
            *r += ", ";
    }

    *r += "])";
    return r;
}

template<class K, class V> str *__dictitervalues<K, V>::__repr__() {
    str *r = new str("dict_values([");
    __ss_int i = p->__len__();

    for (const auto& [key, value] : p->gcd) {
        r->unit += repr(value)->unit;
        if(--i > 0)
            *r += ", ";
    }

    *r += "])";
    return r;
}

template<class K, class V> str *__dictiteritems<K, V>::__repr__() {
    str *r = new str("dict_items([");
    __ss_int i = p->__len__();

    for (const auto& [key, value] : p->gcd) {
        *r += "(";
        r->unit += repr(key)->unit;
        *r += ", ";
        r->unit += repr(value)->unit;
        *r += ")";
        if(--i > 0)
            *r += ", ";
    }

    *r += "])";
    return r;
}

template<class K, class V> __ss_int dict<K, V>::__hash__() {
    throw new TypeError(new str("unhashable type: 'dict'"));
}

/* frozendict */

template<class K, class V> frozendict<K, V>::frozendict()  {
    this->__class__ = cl_frozendict;
    this->hash = -1;
}

template<class K, class V> template<class U> frozendict<K, V>::frozendict(U *other) {
    this->__class__ = cl_frozendict;
    this->hash = -1;
    this->update(other);
}

template<class K, class V> frozendict<K, V>::frozendict(dict<K, V> *p)  {
    this->__class__ = cl_frozendict;
    this->hash = -1;
    this->gcd = p->gcd;
}

template<class K, class V> frozendict<K,V> *frozendict<K,V>::copy() { // TODO virtuals?
    frozendict<K,V> *c = new frozendict<K,V>;
    c->gcd = this->gcd;
    return c;
}

template<class K, class V> __ss_int frozendict<K, V>::__hash__() {
    if (hash != -1)
        return hash;

    /* unsigned: no (undefined) signed overflow */
    __ss_uint_hash_t hash_ = 1927868237UL;

    hash_ *= (__ss_uint_hash_t)this->__len__() + 1;

    /* hash each (key, value) pair as a whole, as hash(frozenset(items())); hashing
       keys and values separately made {1: 2, 3: 4} and {1: 4, 3: 2} collide, and
       pairs with key == value cancel out */
    for (const auto& [key, value] : this->gcd)
        hash_ ^= (__ss_uint_hash_t)hash_shuffle_bits(hash_combine(hasher<K>(key), hasher<V>(value)));

    hash_ ^= (hash_ >> 11) ^ (hash_ >> 25);
    hash_ = hash_ * 69069UL + 907133923UL;
    if ((__ss_int)hash_ == -1)
        hash_ = 590923713UL;

    hash = (__ss_int)hash_;
    return hash;
}

template<class K, class V> str *frozendict<K,V>::__repr__() {
    str *r = new str("frozendict({");
    __ss_int i = this->__len__();

    for (const auto& [key, value] : this->gcd) {
        r->unit += repr(key)->unit;
        *r += ": ";
        r->unit += repr(value)->unit;
        if(--i > 0)
            *r += ", ";
    }

    *r += "})";
    return r;
}

template<class K, class V> frozendict<K,V> *frozendict<K,V>::__or__(dict<K,V> *other) {
    frozendict<K,V> *result = this->copy();
    result->update(other);
    return result;
}

template <class K, class V> template<class U> frozendict<K,V> *frozendict<K,V>::__ior__(U *other) {
    frozendict<K,V> *result = this->copy();
    result->update(other);
    return result;
}

/* dict.fromkeys */

namespace __dict__ {
    template<class A, class B> dict<A, B> *fromkeys(void *, pyiter<A> *f, B b) {
        dict<A, B> *d = new dict<A, B>();
        typename pyiter<A>::for_in_unit e;
        typename pyiter<A>::for_in_loop __3;
        int __2;
        pyiter<A> *__1;
        FOR_IN(e,f,1,2,3)
            d->__setitem__(e, b);
        END_FOR
        return d;
    }

    template<class A> dict<A, void *> *fromkeys(void *, pyiter<A> *f) {
        return fromkeys(NULL, f, (void *)0);
    }

}

namespace __frozendict__ {
    template<class A, class B> frozendict<A, B> *fromkeys(void *, pyiter<A> *f, B b) {
        frozendict<A, B> *d = new frozendict<A, B>();
        typename pyiter<A>::for_in_unit e;
        typename pyiter<A>::for_in_loop __3;
        int __2;
        pyiter<A> *__1;
        FOR_IN(e,f,1,2,3)
            d->__setitem__(e, b);
        END_FOR
        return d;
    }

    template<class A> frozendict<A, void *> *fromkeys(void *, pyiter<A> *f) {
        return fromkeys(NULL, f, (void *)0);
    }

}

#endif
