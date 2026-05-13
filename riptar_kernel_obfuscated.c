#include "riptar_api.h"


static int32_t _m0(int32_t a, int32_t b) {
    int64_t d = (int64_t)a - (int64_t)b;
    return (int32_t)(~((uint32_t)(d >> 63)));
}
static int32_t _m1(int32_t a, int32_t b) { return _m0(b, a); }
static int32_t _m2(int32_t a, int32_t b) {
    int64_t d = (int64_t)b - (int64_t)a;
    return (int32_t)((uint32_t)(d >> 63));
}
static int32_t _m3(int32_t a, int32_t b) {
    int64_t d = (int64_t)a - (int64_t)b;
    return (int32_t)((uint32_t)(d >> 63));
}
static int32_t _m4(int32_t a, int32_t b, int32_t m) {
    return (a & m) | (b & ~m);
}
static q31_t _m5(q31_t a, q31_t b, int32_t m) {
    return (q31_t)((a & m) | (b & ~m));
}
static int32_t _m6(int32_t a, int32_t b) {
    return _m4(a, b, _m3(a, b));
}
static int32_t _m7(int32_t a, int32_t b) {
    return _m4(a, b, _m2(a, b));
}
static q31_t _m8(q31_t a, q31_t b) {
    return (q31_t)_m6((int32_t)a, (int32_t)b);
}
static q31_t _m9(q31_t a, q31_t b) {
    return (q31_t)_m7((int32_t)a, (int32_t)b);
}
static int32_t _ma(int32_t v, int32_t lo, int32_t hi) {
    int32_t ml = _m3(v, lo);
    int32_t mh = _m2(v, hi);
    return _m4(hi, _m4(v, lo, ml), mh);
}
static q31_t _mb(q31_t v, q31_t lo, q31_t hi) {
    return (q31_t)_ma((int32_t)v, (int32_t)lo, (int32_t)hi);
}
static int32_t _mc(int32_t x) {
    int32_t m = x >> 31;
    return (x + m) ^ m;
}
static q31_t _md(q31_t a, q31_t b) {
    int64_t p = (int64_t)a * (int64_t)b;
    p += (1LL << 30);
    return (q31_t)(p >> 31);
}
static q31_t _me(q31_t a, q31_t b) {
    int32_t s = (int32_t)((uint32_t)a + (uint32_t)b);
    int32_t o = ~(a ^ b) & (a ^ s);
    o >>= 31;
    int32_t sat = (a >> 31) ^ (int32_t)0x7FFFFFFF;
    return _m5(sat, s, o);
}
static q31_t _mf(q31_t a, q31_t b) {
    return _me(a, (q31_t)(-(int64_t)b));
}
static q31_t _mg(q31_t cur, q31_t ns) {
    q31_t cc = (q31_t)0x7FFFFFFF - cur;
    q31_t cn = (q31_t)0x7FFFFFFF - ns;
    return (q31_t)0x7FFFFFFF - _md(cc, cn);
}


static gate_result_t _g0(const signal_t *s, const baseline_t *b) {
    (void)b;
    gate_result_t r;
    r.d0 = 1;
    q16_t pd = (q16_t)_mc((int32_t)s->a0 - (int32_t)s->a1);
    q31_t ib = (q31_t)_m6(pd, (int32_t)0x7FFF);
    ib = (q31_t)((int64_t)ib << 16);
    q31_t sc = (q31_t)0x7FFFFFFF - ib;
    sc = _m9(sc, 0);
    sc = _m8(sc, (q31_t)0x7FFFFFFF);
    q31_t nd = (q31_t)0x1999999A;
    q31_t de = (q31_t)_mc((int32_t)(ib - nd));
    q31_t pn = _m8(de, (q31_t)0x7FFFFFFF);
    q31_t fs = (q31_t)0x7FFFFFFF - pn;
    fs = _m9(fs, 0);
    fs = _m8(fs, (q31_t)0x7FFFFFFF);
    r.d1 = fs;
    r.d2 = (q31_t)0x051EB852;
    r.d3 = 0;
    r.d4 = 0;
    return r;
}


static gate_result_t _g1(const signal_t *s, const baseline_t *b) {
    (void)b;
    gate_result_t r;
    r.d0 = 2;
    int32_t fnm = (s->a8 > 0) ? -1 : 0;
    q16_t sf = _m5(s->a8, (q16_t)0x00010000, fnm);
    int64_t ofn = (int64_t)(s->a7) << 16;
    q16_t ofr = (q16_t)(ofn / (int64_t)sf);
    q16_t ofd = (q16_t)_mc((int32_t)ofr - 235930);
    q31_t ofq = (q31_t)((int64_t)ofd << 15);
    q31_t tq = (q31_t)((int64_t)32768 << 15);
    q31_t ofs = (q31_t)0x7FFFFFFF;
    int32_t wt = _m1(ofq, tq);
    q31_t ra = (tq > 0) ? (q31_t)((int64_t)ofq / (int64_t)((uint32_t)tq >> 16)) : 0;
    ra = _m8(ra, (q31_t)0x7FFFFFFF);
    q31_t dc = (q31_t)0x7FFFFFFF - _m8(ra, (q31_t)0x7FFFFFFF);
    ofs = _m5(dc, (q31_t)0x7FFFFFFF, wt);
    int64_t fm = (int64_t)s->a7 + (int64_t)s->a8;
    int64_t pm = (int64_t)s->a9 + (int64_t)s->a10;
    q31_t fc = 0;
    if (pm > 0) {
        fc = (q31_t)_m6((int32_t)(((fm << 16) / pm) >> 16), (int32_t)0x7FFFFFFF);
    }
    q31_t cb = _md((q31_t)0x5999999A, ofs);
    q31_t cc = _md((q31_t)0x33333333, fc);
    cb = _me(cb, cc);
    r.d1 = cb;
    r.d2 = (q31_t)0x051EB852;
    r.d3 = 1;
    r.d4 = 0;
    return r;
}

static gate_result_t _g2(const signal_t *s, const baseline_t *b) {
    (void)b;
    gate_result_t r;
    r.d0 = 3;
    int32_t rnm = (s->a5 > 0) ? -1 : 0;
    q16_t rs = _m5(s->a5, (q16_t)0x00010000, rnm);
    int64_t trn = (int64_t)s->a4 << 16;
    q16_t tr = (q16_t)(trn / (int64_t)rs);
    q16_t nr = (q16_t)0x0000E148;
    q16_t rd = (q16_t)_mc((int32_t)tr - (int32_t)nr);
    q31_t pq = (q31_t)((int64_t)rd << 15);
    q31_t ts = (q31_t)0x7FFFFFFF - _m8(pq, (q31_t)0x7FFFFFFF);
    ts = _m9(ts, 0);
    q31_t tok = (q31_t)0x7FFFFFFF;
    if (s->a6 > s->a5) {
        q16_t to = (q16_t)((int32_t)s->a6 - (int32_t)s->a5);
        q31_t tp = (q31_t)((int64_t)_m6(to, (q16_t)0x7FFF) << 16);
        tok = (q31_t)0x7FFFFFFF - _m8(tp, (q31_t)0x7FFFFFFF);
        tok = _m9(tok, 0);
    }
    q31_t cb = _md((q31_t)0x40000000, ts);
    q31_t tp2 = _md((q31_t)0x40000000, tok);
    cb = _me(cb, tp2);
    r.d1 = cb;
    r.d2 = (q31_t)0x06666666;
    r.d3 = 2;
    r.d4 = 0;
    return r;
}

static gate_result_t _g3(const signal_t *s, const baseline_t *b) {
    (void)b;
    gate_result_t r;
    r.d0 = 4;
    int64_t rs = 0;
    q16_t np = (q16_t)((int64_t)CN * 0x10000 / CP);
    q16_t pr = (q16_t)_mc((int32_t)s->a0 - (int32_t)np);
    rs += (int64_t)pr;
    q16_t nt = (q16_t)((int64_t)CT * 0x10000 / CT);
    q16_t tr = (q16_t)_mc((int32_t)s->a4 - (int32_t)nt);
    rs += (int64_t)tr;
    q16_t nf = (q16_t)((int64_t)CF * 0x10000 / CF);
    q16_t fr = (q16_t)_mc((int32_t)(s->a7 + s->a8) / 2 - (int32_t)nf);
    rs += (int64_t)fr;
    q16_t ar = (q16_t)(rs / 3);
    q31_t rq = (q31_t)((int64_t)ar << 15);
    q31_t ms = (q31_t)0x7FFFFFFF - _m8(rq, (q31_t)0x7FFFFFFF);
    ms = _m9(ms, 0);
    r.d1 = ms;
    r.d2 = (q31_t)0x07AE147B;
    r.d3 = 3;
    r.d4 = ms;
    return r;
}

static q16_t _h0(const signal_t *s, uint8_t d) {
    switch (d) {
        case 0:  return s->a0;
        case 1:  return s->a1;
        case 2:  return s->a2;
        case 3:  return s->a3;
        case 4:  return s->a4;
        case 5:  return s->a5;
        case 6:  return s->a6;
        case 7:  return s->a7;
        case 8:  return s->a8;
        case 9:  return s->a9;
        case 10: return s->a10;
        default: return 0;
    }
}

static void _h1(mdl_context_t *c) {
    c->j0[0].i0 = 0; c->j0[0].i1 = 1; c->j0[0].i2 = 0;
    c->j0[0].i3 = (q31_t)0x6B851EB8; c->j0[0].i4 = (q31_t)0x028F5C29; c->j0[0].i5 = 2; c->j0[0].i6 = 0;
    c->j0[1].i0 = 1; c->j0[1].i1 = 0; c->j0[1].i2 = 4;
    c->j0[1].i3 = (q31_t)0x7999999A; c->j0[1].i4 = (q31_t)0x00A3D70A; c->j0[1].i5 = 2; c->j0[1].i6 = 0;
    c->j0[2].i0 = 2; c->j0[2].i1 = 9; c->j0[2].i2 = 7;
    c->j0[2].i3 = (q31_t)0x73333333; c->j0[2].i4 = (q31_t)0x0147AE14; c->j0[2].i5 = 2; c->j0[2].i6 = 0;
    c->j0[3].i0 = 3; c->j0[3].i1 = 10; c->j0[3].i2 = 8;
    c->j0[3].i3 = (q31_t)0x70A3D70A; c->j0[3].i4 = (q31_t)0x0147AE14; c->j0[3].i5 = 2; c->j0[3].i6 = 0;
    c->j1 = 0; c->j2 = (q31_t)0x7FFFFFFF; c->j3 = 0; c->j4 = 0; c->j5 = 0;
}

static q31_t _h2(const mdl_hypothesis_t *h, const signal_t *s) {
    q16_t xv = _h0(s, h->i1);
    q16_t yv = _h0(s, h->i2);
    q31_t xq = (q31_t)xv;
    if (xq >= 0) xq = xq << 15; else xq = -((-xq) << 15);
    q31_t pr = _md(h->i3, xq);
    pr = _me(pr, h->i4);
    q31_t yq = (q31_t)yv;
    if (yq >= 0) yq = yq << 15; else yq = -((-yq) << 15);
    q31_t rs = (q31_t)_mc((int32_t)(yq - pr));
    q31_t cc = (q31_t)((int64_t)h->i5 * MC << 15);
    q31_t tt = _me(cc, rs);
    tt = _m8(tt, (q31_t)0x7FFFFFFF);
    return tt;
}

static void _h3(mdl_context_t *c, const signal_t *s) {
    q31_t cs[MH];
    q31_t bst = (q31_t)0x7FFFFFFF;
    q31_t wst = 0;
    uint8_t bid = 0;
    for (int32_t i = 0; i < MH; i++) {
        cs[i] = _h2(&c->j0[i], s);
        c->j0[i].i6 = cs[i];
        int32_t bm = _m3(cs[i], bst);
        bst = (q31_t)_m4(cs[i], bst, bm);
        bid = (uint8_t)_m4(i, (int32_t)bid, bm);
        int32_t wm = _m2(cs[i], wst);
        wst = (q31_t)_m4(cs[i], wst, wm);
    }
    c->j1 = bid;
    c->j2 = bst;
    c->j3 = wst;
    q31_t num = wst - bst;
    q31_t den = wst + 1;
    if (den < 0) den = (q31_t)0x7FFFFFFF;
    if (den > 0) {
        int64_t ra = ((int64_t)num << 16) / (int64_t)den;
        ra = _m6((int32_t)(ra << 15), (int32_t)0x7FFFFFFF);
        c->j4 = (q31_t)_m6((int32_t)ra, (int32_t)0x7FFFFFFF);
    } else {
        c->j4 = 0;
    }
    c->j5++;
}

static q31_t _h4(const mdl_context_t *c) { return c->j4; }

static uint8_t _e0(truthimatics_engine_t *e, const signal_t *s, q31_t bg, gate_result_t *ro) {
    uint8_t nr = 0;
    q31_t tci = 0;
    q31_t rem = bg;

    {
        gate_result_t r = _g3(s, &e->k0);
        r.d0 = 4;
        _h3(&e->k2, s);
        q31_t ms = _h4(&e->k2);
        q31_t bl = _md((q31_t)0x40000000, r.d1);
        q31_t mp = _md((q31_t)0x40000000, ms);
        r.d1 = _me(bl, mp);
        ro[nr] = r;
        e->k1[0].c3 = r.d1;
        nr++;
        tci = _mg(tci, r.d1);
        rem -= G1;
        if (rem < 0) rem = 0;
    }

    q31_t dth = (q31_t)DTH;

    {
        int32_t nm = _m3(tci, dth);
        int32_t hb = _m0(rem, (q31_t)G2);
        int32_t sr = nm & hb;
        gate_result_t r = _g0(s, &e->k0);
        r.d0 = 1;
        q31_t ut = _mg(tci, r.d1);
        tci = _m5(ut, tci, sr);
        rem = _m5(rem - G2, rem, sr);
        if (rem < 0) rem = 0;
        ro[nr] = r;
        ro[nr].d1 = _m5(r.d1, 0, sr);
        e->k1[1].c3 = _m5(r.d1, e->k1[1].c3, sr);
        int32_t rc = sr & 1;
        nr = (uint8_t)((int32_t)nr + rc);
    }

    {
        int32_t nm = _m3(tci, dth);
        int32_t hb = _m0(rem, (q31_t)G3);
        int32_t sr = nm & hb;
        gate_result_t r = _g1(s, &e->k0);
        r.d0 = 2;
        q31_t ut = _mg(tci, r.d1);
        tci = _m5(ut, tci, sr);
        rem = _m5(rem - G3, rem, sr);
        if (rem < 0) rem = 0;
        ro[nr] = r;
        ro[nr].d1 = _m5(r.d1, 0, sr);
        e->k1[2].c3 = _m5(r.d1, e->k1[2].c3, sr);
        int32_t rc = sr & 1;
        nr = (uint8_t)((int32_t)nr + rc);
    }

    {
        int32_t nm = _m3(tci, dth);
        int32_t hb = _m0(rem, (q31_t)G4);
        int32_t sr = nm & hb;
        gate_result_t r = _g2(s, &e->k0);
        r.d0 = 3;
        q31_t ut = _mg(tci, r.d1);
        tci = _m5(ut, tci, sr);
        rem = _m5(rem - G4, rem, sr);
        if (rem < 0) rem = 0;
        ro[nr] = r;
        ro[nr].d1 = _m5(r.d1, 0, sr);
        e->k1[3].c3 = _m5(r.d1, e->k1[3].c3, sr);
        int32_t rc = sr & 1;
        nr = (uint8_t)((int32_t)nr + rc);
    }

    return nr;
}

static q31_t _e1(q31_t tci, q31_t unc, const gate_result_t *res, uint8_t nr) {
    q31_t one = (q31_t)0x7FFFFFFF;
    q31_t tn = _md(tci, (q31_t)0x0E38E38E);
    q31_t t1 = _me(tci, tn);
    t1 = _m8(t1, one);
    q31_t omu = one - _m8(unc, one);
    q31_t un = _md(omu, (q31_t)0x06BCA1AF);
    q31_t t2 = _me(omu, un);
    t2 = _m8(t2, one);
    static const q31_t lut[4] = {0, (q31_t)0x2AAAAAAB, (q31_t)0x55555555, (q31_t)0x7FFFFFFF};
    int32_t idx = _m6((int32_t)nr, 3);
    q31_t t3 = lut[idx];
    q31_t wk = one;
    for (int32_t i = 0; i < (int32_t)nr; i++) { wk = _m8(wk, res[i].d1); }
    q31_t wt = _md(wk, (q31_t)0x55555555);
    q31_t t4 = _me(wk, wt);
    t4 = _m8(t4, one);
    q31_t d = _m8(t1, t2);
    d = _m8(d, t3);
    d = _m8(d, t4);
    return d;
}

static verdict_t _e2(q31_t tci, q31_t ds, uint8_t ec, uint8_t nr,
                      const gate_result_t *res, q31_t ep, q31_t al) {
    verdict_t v;
    for (uint8_t zi = 0; zi < 4; zi++) {
        v.e10[zi].d0 = 0; v.e10[zi].d1 = 0; v.e10[zi].d2 = 0;
        v.e10[zi].d3 = 0; v.e10[zi].d4 = 0;
    }
    v.e1 = tci; v.e5 = ds; v.e6 = ep; v.e7 = al; v.e9 = nr;
    for (uint8_t i = 0; i < nr && i < 4; i++) { v.e10[i] = res[i]; }
    v.e4 = ec;
    v.e2 = tci;
    v.e3 = _m9(al, ep);

    q31_t dt = (q31_t)DTH;
    q31_t pt = (q31_t)TP;
    q31_t ut = (q31_t)TU;
    q31_t wt = (q31_t)TW;

    int32_t evm = _m0((int32_t)ec, (int32_t)MG);
    int32_t dm = _m0(ds, dt);
    int32_t tdm = _m0(tci, dt);
    int32_t fdm = dm & tdm & evm;

    int32_t pm = _m0(tci, pt);
    pm = pm & (~fdm);
    pm = pm & evm;

    int32_t um = _m0(tci, ut);
    um = um & (~pm);
    um = um & (~fdm);
    um = um & evm;

    int32_t wm = _m0(tci, wt);
    wm = wm & (~um);
    wm = wm & (~pm);
    wm = wm & (~fdm);
    wm = wm & evm;

    int32_t rm = ~(fdm | pm | um | wm);
    rm = rm >> 31;

    v.e0 = (uint8_t)((VD & (uint32_t)fdm) | (VP & (uint32_t)pm) |
                     (VU & (uint32_t)um) | (VW & (uint32_t)wm) |
                     (VR & (uint32_t)rm));
    v.e8 = (uint8_t)((~((uint32_t)fdm)) & 1);
    return v;
}

static void _e3(truthimatics_engine_t *e, uint8_t wc) {
    q31_t lr = (q31_t)LR;
    int32_t cm = wc ? -1 : 0;
    q31_t one = (q31_t)0x7FFFFFFF;
    q31_t sum = 0;
    for (uint32_t i = 0; i < 4; i++) {
        q31_t w = e->k1[i].c1;
        q31_t ls = e->k1[i].c3;
        q31_t ca = _md(lr, one - w);
        q31_t nwc = _me(w, ca);
        nwc = _m8(nwc, one);
        q31_t wp = _md(lr, _md(w, ls));
        q31_t nww = _mf(w, wp);
        nww = _m9(nww, (q31_t)WM);
        q31_t nw = _m5(nwc, nww, cm);
        nw = _mb(nw, (q31_t)WM, one);
        e->k1[i].c1 = nw;
        e->k5[i] = nw;
        sum = _me(sum, nw);
    }
    if (sum > 0) {
        q31_t def = one - sum;
        q31_t cor = (q31_t)((int64_t)def >> 2);
        for (uint32_t i = 0; i < 4; i++) {
            q31_t ctd = _me(e->k5[i], cor);
            e->k5[i] = _mb(ctd, (q31_t)WM, one);
            e->k1[i].c1 = e->k5[i];
        }
    }
}

void truthimatics_init(truthimatics_engine_t *e) {
    uint32_t *ptr = (uint32_t *)e;
    uint32_t i;
    for (i = 0; i < sizeof(truthimatics_engine_t) / sizeof(uint32_t); i++) { ptr[i] = 0; }
    for (i = (sizeof(truthimatics_engine_t) / sizeof(uint32_t)) * sizeof(uint32_t);
         i < sizeof(truthimatics_engine_t); i++) {
        ((uint8_t *)e)[i] = 0;
    }
    _h1(&e->k2);
    e->k4 = (q31_t)0x7FFFFFFF;
    e->k5[0] = (q31_t)0x40000000; e->k5[1] = (q31_t)0x40000000;
    e->k5[2] = (q31_t)0x40000000; e->k5[3] = (q31_t)0x40000000;
    for (i = 0; i < 4; i++) {
        e->k1[i].c0 = (uint8_t)(i + 1);
        e->k1[i].c1 = e->k5[i];
        e->k1[i].c3 = 0;
        e->k1[i].c4 = (q31_t)0x26666666;
    }
    e->k1[3].c4 = (q31_t)0x1999999A;
    e->k1[0].c2 = (q31_t)G2;
    e->k1[1].c2 = (q31_t)G3;
    e->k1[2].c2 = (q31_t)G4;
    e->k1[3].c2 = (q31_t)G1;
    e->k3 = 0;
}

verdict_t truthimatics_predict(truthimatics_engine_t *e, const signal_t *s, q31_t bg) {
    gate_result_t res[4];
    for (uint8_t i = 0; i < 4; i++) {
        res[i].d0 = 0; res[i].d1 = 0; res[i].d2 = 0;
        res[i].d3 = 0; res[i].d4 = 0;
    }
    uint8_t nr = _e0(e, s, bg, res);
    q31_t tci = 0;
    for (uint8_t i = 0; i < nr; i++) { tci = _mg(tci, res[i].d1); }
    q31_t ep = 0, al = 0;
    uint8_t ne = 0;
    for (uint8_t i = 0; i < nr; i++) {
        ep = _me(ep, res[i].d2);
        al = _me(al, res[i].d2);
        ne++;
    }
    if (ne > 0) {
        q31_t inv = (q31_t)0x7FFFFFFF / ne;
        ep = _md(ep, inv);
        al = _md(al, inv);
    }
    q31_t ds = _e1(tci, ep, res, nr);
    verdict_t v = _e2(tci, ds, nr, nr, res, ep, al);
    e->k3++;
    return v;
}

void truthimatics_feedback(truthimatics_engine_t *e, uint8_t wc, const verdict_t *v) {
    (void)v;
    _e3(e, wc);
}

static uint8_t _s0(const startup_context_t *c, const signal_t *s) {
    const startup_stage_t *st = &c->l0[c->l1];
    int32_t pm = _m0((int32_t)s->a0, (int32_t)st->g1);
    int32_t tm = _m0((int32_t)s->a4, (int32_t)st->g2);
    int32_t fm = _m0((int32_t)s->a7, (int32_t)st->g3);
    return (uint8_t)((pm & tm & fm) & 0xFF);
}

static uint8_t _s1(const startup_context_t *c, uint32_t nms) {
    uint32_t el = nms - c->l2;
    uint32_t to = c->l0[c->l1].g4;
    return (uint8_t)((_m0((int32_t)el, (int32_t)to)) & 0xFF);
}

void startup_init(startup_context_t *c) {
    c->l0[0].g0 = 0; c->l0[0].g1 = (q16_t)((int64_t)SP1 * 0x10000 / CP);
    c->l0[0].g2 = (q16_t)((int64_t)ST1 * 0x10000 / CT); c->l0[0].g3 = (q16_t)((int64_t)SF1 * 0x10000 / CF);
    c->l0[0].g4 = ST; c->l0[0].g5 = 0;
    c->l0[1].g0 = 1; c->l0[1].g1 = (q16_t)((int64_t)SP2 * 0x10000 / CP);
    c->l0[1].g2 = (q16_t)((int64_t)ST2 * 0x10000 / CT); c->l0[1].g3 = (q16_t)((int64_t)SF2 * 0x10000 / CF);
    c->l0[1].g4 = ST; c->l0[1].g5 = 0;
    c->l0[2].g0 = 2; c->l0[2].g1 = (q16_t)((int64_t)SP3 * 0x10000 / CP);
    c->l0[2].g2 = (q16_t)((int64_t)ST3 * 0x10000 / CT); c->l0[2].g3 = (q16_t)((int64_t)SF3 * 0x10000 / CF);
    c->l0[2].g4 = ST; c->l0[2].g5 = 0;
    c->l0[3].g0 = 3; c->l0[3].g1 = (q16_t)((int64_t)SP4 * 0x10000 / CP);
    c->l0[3].g2 = (q16_t)((int64_t)ST4 * 0x10000 / CT); c->l0[3].g3 = (q16_t)((int64_t)SF4 * 0x10000 / CF);
    c->l0[3].g4 = ST; c->l0[3].g5 = 0;
    c->l0[4].g0 = 4; c->l0[4].g1 = (q16_t)((int64_t)SP5 * 0x10000 / CP);
    c->l0[4].g2 = (q16_t)((int64_t)ST5 * 0x10000 / CT); c->l0[4].g3 = (q16_t)((int64_t)SF5 * 0x10000 / CF);
    c->l0[4].g4 = ST; c->l0[4].g5 = 0;
    c->l0[5].g0 = 5; c->l0[5].g1 = (q16_t)((int64_t)SP6 * 0x10000 / CP);
    c->l0[5].g2 = (q16_t)((int64_t)ST6 * 0x10000 / CT); c->l0[5].g3 = (q16_t)((int64_t)SF6 * 0x10000 / CF);
    c->l0[5].g4 = ST; c->l0[5].g5 = 0;
    c->l1 = 0; c->l2 = 0; c->l3 = SI; c->l4 = 0; c->l5 = 0;
    c->l6.h3 = SI;
}

void startup_step(startup_context_t *c, const signal_t *s, uint32_t nms, const verdict_t *v) {
    if (c->l3 != SR && c->l3 != SI) return;
    if (c->l3 == SI) { c->l3 = SR; c->l2 = nms; }
    c->l6.h0 = *s; c->l6.h1 = *v;
    c->l6.h2 = c->l0[c->l1]; c->l6.h4 = nms - c->l2;
    uint8_t tm = _s0(c, s);
    uint8_t to = _s1(c, nms);
    int32_t rl = ((int32_t)c->l1 >> 1) + 1;
    int32_t vok = _m0((int32_t)v->e0, rl);
    int32_t av = _m1((int32_t)v->e0, (int32_t)VR);
    int32_t am = (to ? -1 : 0) | av;
    int32_t adm = (tm ? -1 : 0) & vok & (~am);
    uint8_t os = c->l1;
    uint8_t ils = (os >= NS - 1) ? 0xFF : 0x00;
    int32_t ads = adm & (~((int32_t)ils));
    c->l1 = (uint8_t)((int32_t)os + (ads & 1));
    int32_t cm = adm & ((int32_t)ils);
    c->l2 = (uint32_t)_m4((int32_t)nms, (int32_t)c->l2, ads);
    c->l0[os].g5 = (uint8_t)(adm & 1);
    c->l6.h3 = SR;
    if (am) { c->l3 = SA; c->l5 = to ? 1 : 2; c->l6.h3 = SA; }
    if (cm) { c->l0[c->l1].g5 = 1; c->l3 = SC; c->l6.h3 = SC; }
    c->l4 = nms;
}

uint8_t startup_is_complete(const startup_context_t *c) {
    return (c->l3 == SC) ? 0xFF : 0x00;
}

uint8_t startup_is_aborted(const startup_context_t *c) {
    return (c->l3 == SA) ? 0xFF : 0x00;
}
