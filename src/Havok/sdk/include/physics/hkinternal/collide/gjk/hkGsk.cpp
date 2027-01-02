// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGsk.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <string.h>
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/predgskagent3/hkPredGskAgent3.h>
#include <hkinternal/collide/gjk/penetration/hkConvexPenetrationUtil.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <math.h>

// Name src: inferred.
// FUNCTION PC1.2.1 0x0093AE50 XB1.2.1 0x82864D60 PC1.2 0x00793170 PC1.1 0x0082DD80 PC1.0 0x0082DD00 XB1.0 ?.
// Given the three face weights
// of the tetrahedron it knocks out the weight of one neighbour of every face whose two edge weights are positive, then returns the first
// positive weight index or -1.
static int hkGsk_pickTetraFace(const hkVector4* v, const hkVector4& point, hkReal* w)
{
    for (int i = 0; i < 3; i++)
    {
        int a = hkCollideTriangleUtil::vertexToEdgeLut[i + 2];
        int b = hkCollideTriangleUtil::vertexToEdgeLut[i];
        if (w[a] >= 0.0f && w[b] >= 0.0f)
        {
            hkVector4 va; va.setSub4(v[a], v[i]);
            hkVector4 vb; vb.setSub4(v[b], v[i]);
            hkVector4 q; q.setSub4(point, v[i]);
            hkVector4 vt; vt.setSub4(v[3], v[i]);
            hkReal qa = q.dot3(va);
            hkReal qb = q.dot3(vb);
            hkReal ta = vt.dot3(va);
            hkReal tb = vt.dot3(vb);
            if (tb * qa < ta * qb)
            {
                w[b] = -1.0f;
            }
            else
            {
                w[a] = -1.0f;
            }
        }
    }
    if (w[0] > 0.0f)
    {
        return 0;
    }
    if (w[1] > 0.0f)
    {
        return 1;
    }
    if (w[2] > 0.0f)
    {
        return 2;
    }
    return -1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0093C0C0 XB1.2.1 0x82865EA8 PC1.2 0x007943E0 PC1.1 0x0082EFF0 PC1.0 0x0082EF70 XB1.0 ?.
// Picks the face of
// the tetrahedron the (scaled) point lies furthest outside of; -1 when it is inside, near ties go through hkGsk_pickTetraFace.
static int hkGsk_findTetraFace(const hkVector4* point, const hkVector4* v, hkReal scale)
{
    hkVector4 e12;
    e12.setSub4(v[2], v[1]);
    hkVector4 e20;
    e20.setSub4(v[0], v[2]);
    hkVector4 e01;
    e01.setSub4(v[1], v[0]);
    hkVector4 e03;
    e03.setSub4(v[3], v[0]);
    hkVector4 e13;
    e13.setSub4(v[3], v[1]);
    hkVector4 e23;
    e23.setSub4(v[3], v[2]);
    hkVector4 n[3];
    n[0].setCross(e12, e13);
    n[1].setCross(e20, e23);
    n[2].setCross(e01, e03);
    hkVector4 w;
    w.setSub4(*point, v[3]);
    w.mul4(scale);
    hkVector4 t0 = n[0];
    hkVector4 t1 = n[1];
    hkVector4 t2 = n[2];
    hkVector4 t3 = n[2];
    _MM_TRANSPOSE4_PS(t0.getQuad(), t1.getQuad(), t2.getQuad(), t3.getQuad());
    hkVector4 d;
    d.getQuad() = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t0.getQuad(), _mm_shuffle_ps(w.getQuad(), w.getQuad(), 0x00)),
                                     _mm_mul_ps(t1.getQuad(), _mm_shuffle_ps(w.getQuad(), w.getQuad(), 0x55))),
                          _mm_mul_ps(t2.getQuad(), _mm_shuffle_ps(w.getQuad(), w.getQuad(), 0xaa)));
    hkVector4 sq;
    sq.getQuad() = _mm_mul_ps(d.getQuad(), _mm_and_ps(d.getQuad(), *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask)));
    hkReal r[3];
    for (int i = 0; i < 3; i++)
    {
        hkReal n2 = n[i].dot3(n[i]);
        if (n2 != 0.0f)
        {
            r[i] = sq(i) / n2;
        }
        else
        {
            r[i] = HK_REAL_MAX;
        }
    }
    int best = 1;
    if (r[0] > r[1])
    {
        hkAlgorithm::swap(r[0], r[1]);
        best = 0;
    }
    if (r[1] > r[2])
    {
        hkAlgorithm::swap(r[1], r[2]);
        if (r[0] > r[1])
        {
            r[1] = r[0];
        }
    }
    else
    {
        best = 2;
    }
    if (r[2] < 1.0000001e-6f)
    {
        return -1;
    }
    if (r[2] > 1.1f * r[1])
    {
        return best;
    }
    hkReal ww[4];
    ww[0] = d(0);
    ww[1] = d(1);
    ww[2] = d(2);
    ww[3] = d(3);
    return hkGsk_pickTetraFace(v, *point, ww);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void hkGsk_swapEdgeVertices(hkVector4* vertices, int index)
{
    hkVector4 first(vertices[index]);
    vertices[index] = vertices[index + 1];
    vertices[index + 1] = first;
}

// Name src: OR PDB. Tests which of the three.
// FUNCTION PC1.2.1 0x0093B000 XB1.2.1 0x82864EA8 PC1.2 0x00793320 PC1.1 0x0082DF30 PC1.0 0x0082DEB0 XB1.0 ?.
// Tests which of the three
// triangle edges the point lies outside of, stores the three edge dot products at +0x160 and returns them as a sign mask (7 = inside).
int hkGsk::checkTriangleBoundaries(const hkVector4& a, hkVector4* b, int checkSupport)
{
    hkVector4 edge0;
    edge0.setSub4(b[2], b[1]);
    hkVector4 edge1;
    edge1.setSub4(b[0], b[2]);
    hkVector4 edge2;
    edge2.setSub4(b[1], b[0]);
    hkVector4 normal;
    normal.setCross(edge0, edge1);
    hkVector4 d1;
    d1.setSub4(a, b[1]);
    hkVector4 d2;
    d2.setSub4(a, b[2]);
    hkVector4 d0;
    d0.setSub4(a, b[0]);
    hkVector4 c1;
    c1.setCross(d1, edge0);
    hkVector4 c2;
    c2.setCross(d2, edge1);
    hkVector4 c0;
    c0.setCross(d0, edge2);
    hkVector4 dots;
    // Mask bit i tests the edge opposite triangle vertex i.
    hkVector4Util::dot3_3vs3(c1, normal, c2, normal, c0, normal, dots);
    int mask = _mm_movemask_ps(dots.getQuad()) & 7;
    m_checkTriangleDots = dots;
    if (checkSupport)
    {
        m_support = normal;
        if (mask == 7)
        {
            hkVector4 toVertex;
            toVertex.setSub4(m_verticesA[0], m_verticesBinA[0]);
            if (hkMath::isNegative(normal.dot3(toVertex)))
            {
                m_support.setNeg4(normal);
                hkGsk_swapEdgeVertices(b, 0);
                hkGsk_swapEdgeVertices(b, 4);
                hkReal firstDot = m_checkTriangleDots(0);
                m_checkTriangleDots(0) = m_checkTriangleDots(1);
                m_checkTriangleDots(1) = firstDot;
                setFeatureChange(1);
            }
        }
    }
    return mask;
}

// Name src: OR PDB. Clips the. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0093B220 XB1.2.1 0x82865100 PC1.2 0x00793540 PC1.1 0x0082E150 PC1.0 0x0082E0D0 XB1.0 ?.
// Clips the
// edge vertexA[0..1] against the triangle vertexB[0..2]: either the edge crosses the triangle plane (penetration or an edge-edge case through
// closestLineSegLineSeg), or the triangle region test decides which vertex of the edge/triangle to drop.
hkGsk::NextCase hkGsk::processEdgeTriangle(hkVector4* vertexA, hkVector4* vertexB, int& dimA, int& dimB, hkBool comingFromEdgeEdge, int supportType)
{
    if (comingFromEdgeEdge)
    {
		hkVector4* vertexB2 = vertexB + 2;
        hkVector4 e0;
		e0.setSub4(vertexB[1], *vertexB2);
        hkVector4 e1;
		e1.setSub4(vertexB[0], *vertexB2);
        hkVector4 normal;
        normal.setCross(e0, e1);
        hkVector4 d0;
        d0.setSub4(vertexA[0], vertexB[0]);
        hkVector4 d1;
        d1.setSub4(vertexA[1], vertexB[0]);
        hkSimdReal dot0 = normal.dot3(d0);
        hkSimdReal dot1 = normal.dot3(d1);
        if ((_mm_movemask_ps(dot1.getQuad()) ^ _mm_movemask_ps(dot0.getQuad())) & 1)
        {
            hkSimdReal t = _mm_div_ss(dot0.getQuad(), _mm_sub_ss(dot0.getQuad(), dot1.getQuad()));
            hkVector4 p;
            p.setInterpolate4(vertexA[0], vertexA[1], t);
            if (checkTriangleBoundaries(p, vertexB, 0) == 7)
            {
                return NEXT_IS_PENETRATION;
            }
        }
        else
        {
            hkReal a0 = dot0;
            hkReal a1 = dot1;
            if (hkMath::fabs(a0) > hkMath::fabs(a1))
            {
                hkAlgorithm::swap(vertexA[0], vertexA[1]);
                hkAlgorithm::swap(vertexA[4], vertexA[5]);
            }
            if (checkTriangleBoundaries(vertexA[0], vertexB, 1) == 7)
            {
                dimA--;
                return NEXT_IS_BREAK;
            }
        }
        hkVector4 dir;
        dir.setSub4(vertexA[1], vertexA[0]);
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r0;
		hkCollideTriangleUtil::closestLineSegLineSeg(vertexA[0], dir, *vertexB2, e0, r0);
        hkCollideTriangleUtil::ClosestLineSegLineSegResult r1;
		hkCollideTriangleUtil::closestLineSegLineSeg(vertexA[0], dir, *vertexB2, e1, r1);
        int idx = (r0.m_distanceSquared > r1.m_distanceSquared) ? 1 : 0;
		vertexB[idx] = *vertexB2;
        vertexB[idx + 4] = vertexB[6];
        dimB--;
        return NEXT_IS_EDGE_EDGE;
    }
    hkVector4 oldDots = m_checkTriangleDots;
    hkVector4 d1;
    d1.setSub4(vertexA[1], vertexB[0]);
    hkSimdReal dA1 = m_support.dot3(d1);
    hkVector4 d0;
    d0.setSub4(vertexA[0], vertexB[0]);
    hkSimdReal dA0 = m_support.dot3(d0);
    hkSimdReal product = _mm_mul_ss(dA0.getQuad(), dA1.getQuad());
    if (_mm_movemask_ps(product.getQuad()) & 1)
    {
        hkSimdReal t = _mm_div_ss(dA0.getQuad(), _mm_sub_ss(dA0.getQuad(), dA1.getQuad()));
        hkVector4 p;
        p.setInterpolate4(vertexA[0], vertexA[1], t);
        if (checkTriangleBoundaries(p, vertexB, 0) == 7)
        {
            return NEXT_IS_PENETRATION;
        }
    }
    int mask = checkTriangleBoundaries(vertexA[1], vertexB, 0);
    if (mask == 7)
    {
        dimA--;
        vertexA[0] = vertexA[1];
        vertexA[4] = vertexA[5];
        m_supportState = supportType;
        return NEXT_IS_BREAK;
    }
    if (mask == 6)
    {
        goto remove_b0;
    }
    if (mask == 5)
    {
        goto remove_b1;
    }
    if (mask == 3)
    {
        goto remove_b2;
    }
    if (mask == 1)
    {
        if ((m_checkTriangleDots(1) - oldDots(1)) * oldDots(2) > (m_checkTriangleDots(2) - oldDots(2)) * oldDots(1))
        {
            goto remove_b2;
        }
        goto remove_b1;
    }
    if (mask == 2)
    {
        if ((m_checkTriangleDots(2) - oldDots(2)) * oldDots(0) > (m_checkTriangleDots(0) - oldDots(0)) * oldDots(2))
        {
            goto remove_b0;
        }
        goto remove_b2;
    }
    if (mask == 4)
    {
        if ((m_checkTriangleDots(0) - oldDots(0)) * oldDots(1) > (m_checkTriangleDots(1) - oldDots(1)) * oldDots(0))
        {
            goto remove_b1;
        }
    }
remove_b0:
    dimB--;
    vertexB[0] = vertexB[2];
    vertexB[4] = vertexB[6];
    return NEXT_IS_EDGE_EDGE;
remove_b1:
    dimB--;
    vertexB[1] = vertexB[2];
    vertexB[5] = vertexB[6];
    return NEXT_IS_EDGE_EDGE;
remove_b2:
    dimB--;
    return NEXT_IS_EDGE_EDGE;
}

// Name src: OR PDB. The two shapes overlap: pad both simplices up to four vertices, run the penetration depth. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0093C350 XB1.2.1 0x828660D0 PC1.2 0x00794670 PC1.1 0x0082F280 PC1.0 0x0082F200 XB1.0 ?.
// The two shapes overlap: pad both simplices up to four vertices, run the penetration depth
// solver on the difference simplex, drop duplicate vertices (by their 24-bit ids), re-transform B's vertices into A and store the new support.
void hkGsk::handlePenetration(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb)
{
    int simplexSize = 4;
    if (m_dimB >= 3)
    {
        if (m_dimB > 3)
        {
            m_verticesA[3] = m_verticesA[0];
        }
        else if (m_dimA > 1)
        {
            m_verticesA[3] = m_verticesA[1];
            m_verticesBinB[3] = m_verticesBinB[0];
            m_verticesBinA[3] = m_verticesBinA[0];
        }
        else
        {
            simplexSize = 3;
        }
        m_verticesA[1] = m_verticesA[0];
        m_verticesA[2] = m_verticesA[0];
    }
    else if (m_dimA >= 3)
    {
        if (m_dimA > 3)
        {
            m_verticesBinB[3] = m_verticesBinB[0];
            m_verticesBinA[3] = m_verticesBinA[0];
        }
        else if (m_dimB > 1)
        {
            m_verticesA[3] = m_verticesA[0];
            m_verticesBinB[3] = m_verticesBinB[1];
            m_verticesBinA[3] = m_verticesBinA[1];
        }
        else
        {
            simplexSize = 3;
        }
        m_verticesBinB[1] = m_verticesBinB[0];
        m_verticesBinA[1] = m_verticesBinA[0];
        m_verticesBinB[2] = m_verticesBinB[0];
        m_verticesBinA[2] = m_verticesBinA[0];
    }
    else
    {
        simplexSize = 1;
    }
    hkVector4 simplex[4];
    for (int i = 0; i < simplexSize; i++)
    {
        simplex[i].setSub4(m_verticesA[i], m_verticesBinA[i]);
    }
    hkGskOut out;
    hkCalculatePenetrationDepth(shapeA, shapeB, aTb, 1.0e-4f, m_verticesA, m_verticesBinB, simplex, &simplexSize, out);
    if (simplexSize == 1)
    {
        m_dimB = 1;
        m_dimA = 1;
        setFeatureChange(1);
        m_support = out.m_normalInA;
        return;
    }
    m_dimB = 3;
    m_dimA = 3;
    int idA2 = m_verticesA[2].getInt24W();
    int idA1 = m_verticesA[1].getInt24W();
    if (idA1 == idA2 || m_verticesA[0].getInt24W() == idA2)
    {
        m_dimA = 2;
    }
    if (m_verticesA[0].getInt24W() == idA1)
    {
        m_dimA--;
        m_verticesA[0] = m_verticesA[m_dimA];
    }
    int idB2 = m_verticesBinB[2].getInt24W();
    int idB1 = m_verticesBinB[1].getInt24W();
    if (idB1 == idB2 || m_verticesBinB[0].getInt24W() == idB2)
    {
        m_dimB--;
    }
    if (m_dimB >= 2 && m_verticesBinB[0].getInt24W() == idB1)
    {
        m_dimB--;
        m_verticesBinB[0] = m_verticesBinB[m_dimB];
    }
    hkVector4& vertexB0 = m_verticesBinA[0];
    hkVector4Util::transformPoints(aTb, m_verticesBinB, m_dimB, &vertexB0);
    if (m_dimA + m_dimB > 4)
    {
        reduceDimensionExtended();
    }
    if (m_dimA == 2 && m_dimB == 2)
    {
        hkVector4 edgeA;
        edgeA.setSub4(m_verticesA[1], m_verticesA[0]);
        hkVector4 edgeB;
        edgeB.setSub4(m_verticesBinA[1], vertexB0);
        hkCollideTriangleUtil::closestLineSegLineSeg(m_verticesA[0], edgeA, vertexB0, edgeB, m_closestLineLineResult);
    }
    setFeatureChange(1);
    m_support = out.m_normalInA;
}

// The A / B support expansion attempts of getClosestFeature (the game expands them in two places, once per iteration
// parity). Accepts the new supporting vertex only when it moves the simplex far enough along the search direction
// (the squared-and-signed distance has to exceed tol) and is not a duplicate of a simplex vertex.
// Name src: TH1 PDB. Both edge arrays have a parallel four-vector block.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION
static HK_FORCE_INLINE hkReal hkGsk_maxAbs3(const hkVector4& v)
{
    hkReal mx = hkMath::fabs(v(0));
    hkReal my = hkMath::fabs(v(1));
    hkReal mz = hkMath::fabs(v(2));
    if (my > mx) mx = my;
    if (mz > mx) mx = mz;
    return mx;
}

static HK_FORCE_INLINE void hkGsk_scaleDownIfLarge(hkVector4& v)
{
    hkReal m = hkGsk_maxAbs3(v);
    if (m > 1.0e4f)
    {
        v.mul4(1.0f / m);
    }
    else if (!(m >= 0.0f))
    {
        v.setZero4();
    }
}
#endif

static HK_FORCE_INLINE void process_point_edge(hkVector4* vertexA, hkVector4* vertexB, int& dimB, hkVector4& support, hkGsk::SupportTypes stype)
{
    hkVector4 edge;
    edge.setSub4(vertexB[1], vertexB[0]);
    hkVector4 p0;
    p0.setSub4(vertexB[0], vertexA[0]);
    hkVector4 p1;
    p1.setSub4(vertexB[1], vertexA[0]);
    hkSimdReal d1 = p1.dot3(edge);
    hkSimdReal d0 = p0.dot3(edge);
    int s1 = hkMath::isNegative(d1);
    int s0 = hkMath::isNegative(d0);
    if (s1 != s0)
    {
        hkVector4 c;
#ifdef VIBLIVION
        hkVector4 edgeDir = edge;
        hkVector4 p0Dir = p0;
        hkGsk_scaleDownIfLarge(edgeDir);
        hkGsk_scaleDownIfLarge(p0Dir);
        c.setCross(edgeDir, p0Dir);
        hkGsk_scaleDownIfLarge(c);
        if (stype == hkGsk::BUILD_POS_SUPPORT)
        {
            support.setCross(edgeDir, c);
        }
        else
        {
            support.setCross(c, edgeDir);
        }
#else
        c.setCross(p1, p0);
        if (stype == hkGsk::BUILD_POS_SUPPORT)
        {
            support.setCross(edge, c);
        }
        else
        {
            support.setCross(c, edge);
        }
#endif
        return;
    }
    if (s1)
    {
        vertexB[0] = vertexB[1];
        vertexB[4] = vertexB[5];
    }
    dimB--;
    if (stype == hkGsk::BUILD_POS_SUPPORT)
    {
        support.setSub4(vertexA[0], vertexB[0]);
    }
    else
    {
        support.setSub4(vertexB[0], vertexA[0]);
    }
}

// Name src: OR PDB. Iterative GJK: transforms B's simplex into A's space, then keeps reducing the (dimA, dimB) simplex pair to the.
// FUNCTION PC1.2.1 0x0093C690 XB1.2.1 0x82866480 PC1.2 0x007949B0 PC1.1 0x0082F5C0 PC1.0 0x0082F540 XB1.0 ?.
// Iterative GJK: transforms B's simplex into A's space, then keeps reducing the (dimA, dimB) simplex pair to the
// feature closest to the origin of the Minkowski difference (vertex/edge/triangle cases dispatched on dimA<<3|dimB) and expanding it with new supporting vertices
// until it stops improving. A tetrahedron that encloses the origin means the shapes penetrate (handlePenetration / HK_GSK_PENETRATING).
hkGskStatus hkGsk::getClosestFeature(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkVector4& separatingNormalOut)
{
    hkVector4Util::transformPoints(aTb, m_verticesBinB, m_dimB, m_verticesBinA);
    int loopCounter = 0;
    hkReal eps = 1.0e-10f;
    int oldSum;
    int penetrating;
    hkReal tol;
restart:
    eps = eps + eps;
    loopCounter++;
    oldSum = m_dimA + m_dimB;
    m_supportState = SUPPORT_CHANGED;
    for (;;)
    {
        switch ((m_dimA << 3) | m_dimB)
        {
        case 0x13:  /* (2,3): edge A against triangle B */
        {
            NextCase r = processEdgeTriangle(m_verticesA, m_verticesBinA, m_dimA, m_dimB, m_lastDimB == 2, 1);
            switch (r)
            {
            case NEXT_IS_PENETRATION:
                goto penetratingExit;
            case NEXT_IS_EDGE_EDGE:
                goto edgeEdge;
            default:
                goto found;
            }
        }
        case 0x1A:  /* (3,2): triangle A against edge B */
        {
            NextCase r = processEdgeTriangle(m_verticesBinA, m_verticesA, m_dimB, m_dimA, m_lastDimB == 2, -1);
            switch (r)
            {
            case NEXT_IS_PENETRATION:
                goto penetratingExit;
            case NEXT_IS_EDGE_EDGE:
                goto edgeEdge;
            default:
                goto found;
            }
        }
        case 0x12:  /* (2,2): edge against edge */
        edgeEdge:
        {
            hkVector4 dirA;
            dirA.setSub4(m_verticesA[1], m_verticesA[0]);
            hkVector4 dirB;
            dirB.setSub4(m_verticesBinA[1], m_verticesBinA[0]);
            int r = hkCollideTriangleUtil::closestLineSegLineSeg(m_verticesA[0], dirA, m_verticesBinA[0], dirB, m_closestLineLineResult);
            if (r == 0)
            {
                m_support.setCross(dirA, dirB);
                hkVector4 diff;
                diff.setSub4(m_verticesA[0], m_verticesBinA[0]);
                if (hkMath::isNegative(m_support.dot3(diff)))
                {
                    m_support.setNeg4(m_support);
                }
                goto found;
            }
            if (r & 1)
            {
                m_verticesA[0] = m_verticesA[1];
                m_dimA = 1;
            }
            else if (r & 2)
            {
                m_dimA = 1;
            }
            if (r & 4)
            {
                m_verticesBinA[0] = m_verticesBinA[1];
                m_verticesBinB[0] = m_verticesBinB[1];
                m_dimB = 1;
            }
            else if (r & 8)
            {
                m_dimB = 1;
            }
            continue;
        }
        case 0x0C:  /* (1,4): vertex A against tetrahedron B */
        {
            int face = hkGsk_findTetraFace(&m_verticesA[0], m_verticesBinA, 1.0f);
            if (face < 0)
            {
                goto penetratingExit;
            }
            m_dimB--;
            m_verticesBinA[face] = m_verticesBinA[3];
            m_verticesBinB[face] = m_verticesBinB[3];
            goto vertexTriangle;
        }
        case 0x0B:  /* (1,3): vertex A against triangle B */
        vertexTriangle:
        {
            int mask = checkTriangleBoundaries(m_verticesA[0], m_verticesBinA, 1);
            if (mask == 7)
            {
                goto found;
            }
            int idx = hkCollideTriangleUtil::maskToIndex[mask];
            if (idx < 0)
            {
                idx += 8;
                if (idx > 3)
                {
                    idx = 1;
                }
                m_dimB--;
                m_verticesBinA[idx] = m_verticesBinA[2];
                m_verticesBinB[idx] = m_verticesBinB[2];
                goto vertexEdge;
            }
            int prev = hkCollideTriangleUtil::vertexToEdgeLut[idx];
            int next = hkCollideTriangleUtil::vertexToEdgeLut[idx + 2];
            hkVector4 v;
            v.setSub4(m_verticesA[0], m_verticesBinA[idx]);
            hkVector4 dNext;
            dNext.setSub4(m_verticesBinA[next], m_verticesBinA[idx]);
            hkVector4 dPrev;
            dPrev.setSub4(m_verticesBinA[prev], m_verticesBinA[idx]);
            m_dimB = 2;
            if (hkMath::isNegative(v.dot3(dPrev)))
            {
                const hkSimdReal nextProjection = v.dot3(dNext);
                m_verticesBinA[prev] = m_verticesBinA[2];
                m_verticesBinB[prev] = m_verticesBinB[2];
                if (!(hkMath::isNegative(nextProjection)))
                {
                    continue;
                }
                if (next == m_dimB)
                {
                    next = prev;
                }
                m_dimB--;
                m_verticesBinA[next] = m_verticesBinA[m_dimB];
                m_verticesBinB[next] = m_verticesBinB[m_dimB];
            }
            else
            {
                m_verticesBinA[next] = m_verticesBinA[2];
                m_verticesBinB[next] = m_verticesBinB[2];
            }
            continue;
        }
        case 0x0A:  /* (1,2): vertex A against edge B */
        vertexEdge:
        {
            process_point_edge(m_verticesA, m_verticesBinA, m_dimB, m_support, BUILD_POS_SUPPORT);
            goto found;
        }
        case 0x21:  /* (4,1): tetrahedron A against vertex B */
        {
            int face = hkGsk_findTetraFace(&m_verticesBinA[0], m_verticesA, -1.0f);
            if (face < 0)
            {
                goto penetratingExit;
            }
            m_dimA--;
            m_verticesA[face] = m_verticesA[3];
            goto triangleVertex;
        }
        case 0x19:  /* (3,1): triangle A against vertex B */
        triangleVertex:
        {
            int mask = checkTriangleBoundaries(m_verticesBinA[0], m_verticesA, -1);
            if (mask == 7)
            {
                goto found;
            }
            int idx = hkCollideTriangleUtil::maskToIndex[mask];
            if (idx < 0)
            {
                idx += 8;
                if (idx > 3)
                {
                    idx = 1;
                }
                m_dimA--;
                m_verticesA[idx] = m_verticesA[2];
                goto edgeVertex;
            }
            int prev = hkCollideTriangleUtil::vertexToEdgeLut[idx];
            int next = hkCollideTriangleUtil::vertexToEdgeLut[idx + 2];
            hkVector4 v;
            v.setSub4(m_verticesBinA[0], m_verticesA[idx]);
            hkVector4 dNext;
            dNext.setSub4(m_verticesA[next], m_verticesA[idx]);
            hkVector4 dPrev;
            dPrev.setSub4(m_verticesA[prev], m_verticesA[idx]);
            m_dimA = 2;
            if (hkMath::isNegative(v.dot3(dPrev)))
            {
                const hkSimdReal nextProjection = v.dot3(dNext);
                m_verticesA[prev] = m_verticesA[2];
                if (!(hkMath::isNegative(nextProjection)))
                {
                    continue;
                }
                if (next == m_dimA)
                {
                    next = prev;
                }
                m_dimA--;
                m_verticesA[next] = m_verticesA[m_dimA];
            }
            else
            {
                m_verticesA[next] = m_verticesA[2];
            }
            continue;
        }
        case 0x11:  /* (2,1): edge A against vertex B */
        edgeVertex:
        {
            process_point_edge(m_verticesBinA, m_verticesA, m_dimA, m_support, BUILD_NEG_SUPPORT);
            goto found;
        }
        case 0x09:  /* (1,1): vertex against vertex */
        {
            m_support.setSub4(m_verticesA[0], m_verticesBinA[0]);
            goto found;
        }
        default:
            goto penetratingExit;
        }
    }
penetratingExit:
    penetrating = 1;
    goto check;
found:
    m_lastDimB = m_dimB;
    penetrating = 0;
check:
    {
#ifdef VIBLIVION
        hkGsk_scaleDownIfLarge(m_support);
#endif
        hkReal n2 = m_support.lengthSquared3();
        hkVector4 diff;
        diff.setSub4(m_verticesA[0], m_verticesBinA[0]);
        m_featureChange |= (m_dimA + m_dimB - oldSum);
        hkReal d = diff.dot3(m_support);
        if (!penetrating)
        {
            if (!(hkMath::fabs(d) * d <= n2 * eps) && !(n2 < eps))
            {
                tol = n2 * eps;
                if ((loopCounter & 1) && m_dimA != m_maxDimA && m_supportState != DONT_CALL_GET_SUPPORTING_VERTEX_A)
                {
                    hkVector4 direction;
                    direction.setNeg4(m_support);
                    shapeA->getSupportingVertex(direction, m_verticesA[m_dimA]);
                    hkVector4 d;
                    d.setSub4(m_verticesA[m_dimA], m_verticesA[0]);
                    hkReal x = d.dot3(direction);
                    if (hkMath::fabs(x) * x > tol)
                    {
                        switch (m_dimA)
                        {
                        case 3:
                            {
                                hkVector4 d2;
                                d2.setSub4(m_verticesA[m_dimA], m_verticesA[2]);
                                hkReal x2 = d2.dot3(direction);
                                if (hkMath::fabs(x2) * x2 < tol)
                                {
                                    goto tryExpandA_failed1;
                                }
                            }
                        case 2:
                            {
                                hkVector4 d1;
                                d1.setSub4(m_verticesA[m_dimA], m_verticesA[1]);
                                hkReal x1 = d1.dot3(direction);
                                if (hkMath::fabs(x1) * x1 < tol)
                                {
                                    goto tryExpandA_failed1;
                                }
                            }
                        }
                        m_dimA++;
                        setFeatureChange(1);
                        goto restart;
                    }
                }
            tryExpandA_failed1:
                if (m_dimB != m_maxDimB && m_supportState != DONT_CALL_GET_SUPPORTING_VERTEX_B)
                {
                    hkVector4 direction;
                    direction._setRotatedInverseDir(aTb.getRotation(), m_support);
                    shapeB->getSupportingVertex(direction, m_verticesBinB[m_dimB]);
                    hkVector4 d;
                    d.setSub4(m_verticesBinB[m_dimB], m_verticesBinB[0]);
                    hkReal x = d.dot3(direction);
                    if (hkMath::fabs(x) * x > tol)
                    {
                        switch (m_dimB)
                        {
                        case 3:
                            {
                                hkVector4 d2;
                                d2.setSub4(m_verticesBinB[m_dimB], m_verticesBinB[2]);
                                hkReal x2 = d2.dot3(direction);
                                if (hkMath::fabs(x2) * x2 < tol)
                                {
                                    goto tryExpandB_failed1;
                                }
                            }
                        case 2:
                            {
                                hkVector4 d1;
                                d1.setSub4(m_verticesBinB[m_dimB], m_verticesBinB[1]);
                                hkReal x1 = d1.dot3(direction);
                                if (hkMath::fabs(x1) * x1 < tol)
                                {
                                    goto tryExpandB_failed1;
                                }
                            }
                        }
                        m_verticesBinA[m_dimB]._setTransformedPos(aTb, m_verticesBinB[m_dimB]);
                        m_dimB++;
                        setFeatureChange(1);
                        goto restart;
                    }
                }
            tryExpandB_failed1:
                if (!(loopCounter & 1) && m_dimA != m_maxDimA && m_supportState != DONT_CALL_GET_SUPPORTING_VERTEX_A)
                {
                    hkVector4 direction;
                    direction.setNeg4(m_support);
                    shapeA->getSupportingVertex(direction, m_verticesA[m_dimA]);
                    hkVector4 d;
                    d.setSub4(m_verticesA[m_dimA], m_verticesA[0]);
                    hkReal x = d.dot3(direction);
                    if (hkMath::fabs(x) * x > tol)
                    {
                        switch (m_dimA)
                        {
                        case 3:
                            {
                                hkVector4 d2;
                                d2.setSub4(m_verticesA[m_dimA], m_verticesA[2]);
                                hkReal x2 = d2.dot3(direction);
                                if (hkMath::fabs(x2) * x2 < tol)
                                {
                                    goto tryExpandA_failed2;
                                }
                            }
                        case 2:
                            {
                                hkVector4 d1;
                                d1.setSub4(m_verticesA[m_dimA], m_verticesA[1]);
                                hkReal x1 = d1.dot3(direction);
                                if (hkMath::fabs(x1) * x1 < tol)
                                {
                                    goto tryExpandA_failed2;
                                }
                            }
                        }
                        m_dimA++;
                        setFeatureChange(1);
                        goto restart;
                    }
                }
            tryExpandA_failed2:
                goto finalize;
            }
#ifdef VIBLIVION
            else if (m_dimA + m_dimB < 4)
            {
                // At large separations, float32 cancellation in cross products or
                // nearly collinear edges can make d <= 0 or n2 < eps on a separated
                // reduced simplex; compute the closest separation directly instead of
                // falsely entering handlePenetration().
                hkVector4 sep;
                sep.setZero4();
                bool hasSep = false;
                const int caseId = (m_dimA << 3) | m_dimB;
                if (caseId == 0x09)
                {
                    sep = diff;
                    hasSep = true;
                }
                else if (caseId == 0x0A)
                {
                    hkVector4 e;
                    e.setSub4(m_verticesBinA[1], m_verticesBinA[0]);
                    hkReal eMax = hkGsk_maxAbs3(e);
                    hkVector4 eScaled = e;
                    hkVector4 diffScaled = diff;
                    if (eMax > 1.0e4f)
                    {
                        hkReal inv = 1.0f / eMax;
                        eScaled.mul4(inv);
                        diffScaled.mul4(inv);
                    }
                    hkReal e2 = eScaled.lengthSquared3();
                    if (e2 > 0.0f)
                    {
                        hkReal t = diffScaled.dot3(eScaled) / e2;
                        if (t <= 0.0f)
                        {
                            m_dimB = 1;
                            sep = diff;
                        }
                        else if (t >= 1.0f)
                        {
                            m_verticesBinA[0] = m_verticesBinA[1];
                            m_verticesBinB[0] = m_verticesBinB[1];
                            m_dimB = 1;
                            sep.setSub4(m_verticesA[0], m_verticesBinA[0]);
                        }
                        else
                        {
                            hkVector4 closest;
                            closest.setAddMul4(m_verticesBinA[0], e, t);
                            sep.setSub4(m_verticesA[0], closest);
                        }
                        hasSep = true;
                    }
                }
                else if (caseId == 0x11)
                {
                    hkVector4 e;
                    e.setSub4(m_verticesA[1], m_verticesA[0]);
                    hkReal eMax = hkGsk_maxAbs3(e);
                    hkVector4 bToA0;
                    bToA0.setSub4(m_verticesBinA[0], m_verticesA[0]);
                    hkVector4 eScaled = e;
                    hkVector4 bToA0Scaled = bToA0;
                    if (eMax > 1.0e4f)
                    {
                        hkReal inv = 1.0f / eMax;
                        eScaled.mul4(inv);
                        bToA0Scaled.mul4(inv);
                    }
                    hkReal e2 = eScaled.lengthSquared3();
                    if (e2 > 0.0f)
                    {
                        hkReal t = bToA0Scaled.dot3(eScaled) / e2;
                        if (t <= 0.0f)
                        {
                            m_dimA = 1;
                            sep = diff;
                        }
                        else if (t >= 1.0f)
                        {
                            m_verticesA[0] = m_verticesA[1];
                            m_dimA = 1;
                            sep.setSub4(m_verticesA[0], m_verticesBinA[0]);
                        }
                        else
                        {
                            hkVector4 closest;
                            closest.setAddMul4(m_verticesA[0], e, t);
                            sep.setSub4(closest, m_verticesBinA[0]);
                        }
                        hasSep = true;
                    }
                }
                else if (caseId == 0x12)
                {
                    if (m_closestLineLineResult.m_distanceSquared > 1.0e-6f)
                    {
                        sep = m_closestLineLineResult.m_closestAminusClosestB;
                        hasSep = true;
                    }
                }
                if (hasSep)
                {
                    hkVector4 curDiff;
                    curDiff.setSub4(m_verticesA[0], m_verticesBinA[0]);
                    hkVector4 curDiffScaled = curDiff;
                    hkVector4 sepScaled = sep;
                    hkGsk_scaleDownIfLarge(curDiffScaled);
                    hkGsk_scaleDownIfLarge(sepScaled);
                    if (sepScaled.lengthSquared3() > 1.0e-12f && curDiffScaled.dot3(sepScaled) > 0.0f)
                    {
                        m_support = sepScaled;
                        goto finalize;
                    }
                }
            }
#endif
        }
    }
    if (!m_doNotHandlePenetration)
    {
        handlePenetration(shapeA, shapeB, aTb);
finalize:
        hkVector4 diff;
        diff.setSub4(m_verticesA[0], m_verticesBinA[0]);
        m_support.normalize3();
        separatingNormalOut = m_support;
        hkReal dist = diff.dot3(m_support);
        separatingNormalOut(3) = dist;
        m_support(3) = dist;
        return HK_GSK_OK;
    }
    if (m_dimA + m_dimB > 4)
    {
        if (m_dimA > m_dimB)
        {
            m_dimA = 3;
            m_dimB = 1;
        }
        else
        {
            m_dimA = 1;
            m_dimB = 3;
        }
    }
    return HK_GSK_PENETRATING;
}

// Name src: TDU PDB. Loads the cached support vertices of both.
// FUNCTION PC1.2.1 0x0093D4A0 XB1.2.1 0x828671B8 PC1.2 0x007957C0 PC1.1 0x008303D0 PC1.0 0x00830350 XB1.0 ?.
// Loads the cached support vertices of both
// shapes, runs the closest-feature solver, writes back the cache when the feature changed and reports the separating normal (w = distance) and the
// point on B when the shapes are closer than the collision tolerance.
hkResult hkGsk::getClosestPoint(const GetClosesetPointInput& input, hkGskCache& cache, hkVector4& separatingNormalOut, hkVector4& pointOnBOut)
{
    const hkConvexShape* shapeA = input.m_shapeA;
    const hkConvexShape* shapeB = input.m_shapeB;
    hkGsk gsk(&cache);
    shapeA->convertVertexIdsToVertices(cache.m_vertices, gsk.m_dimA, gsk.m_verticesA);
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, gsk.m_verticesBinB);
    hkVector4 sepNormal;
    gsk.getClosestFeature(input.m_shapeA, input.m_shapeB, *input.m_aTb, sepNormal);
    gsk.exitAndExportCache(cache);
    hkReal dist = sepNormal(3) - input.m_shapeA->getRadius() - input.m_shapeB->getRadius();
    separatingNormalOut._setRotatedDir(input.m_transformA->getRotation(), sepNormal);
    separatingNormalOut(3) = dist;
    if (!(dist < input.m_collisionTolerance))
    {
        return HK_FAILURE;
    }
    hkVector4 base;
    if (gsk.m_dimA == 1)
    {
        hkReal t = input.m_shapeB->getRadius() - sepNormal(3);
        base.setAddMul4(gsk.m_verticesA[0], sepNormal, t);
    }
    else if (gsk.m_dimB == 1)
    {
        hkReal t = input.m_shapeB->getRadius();
        base.setAddMul4(gsk.m_verticesBinA[0], sepNormal, t);
    }
    else
    {
        hkReal t = input.m_shapeB->getRadius() - sepNormal(3);
        base.setAddMul4(gsk.m_closestLineLineResult.m_closestPointA, sepNormal, t);
    }
    pointOnBOut._setTransformedPos(*input.m_transformA, base);
    return HK_SUCCESS;
}

// Name src: OR PDB. A triangle-triangle simplex is reduced to vertex-triangle when a vertex of one side.
// FUNCTION PC1.2.1 0x0093B7D0 XB1.2.1 0x82865750 PC1.2 0x00793AF0 PC1.1 0x0082E700 PC1.0 0x0082E680 XB1.0 ?.
// A triangle-triangle simplex is reduced to vertex-triangle when a vertex of one side
// lies inside the other triangle; otherwise the closest edge pair is kept and each triangle drops the vertex opposite its edge.
void hkGsk::reduceDimensionExtended()
{
	if (m_dimB == 3)
	{
		for (int i = 0; i < m_dimA; i++)
		{
			if (checkTriangleBoundaries(m_verticesA[i], m_verticesBinA, 0) == 7)
			{
				m_verticesA[0] = m_verticesA[i];
				m_dimA = 1;
				return;
			}
		}
	}
	if (m_dimA == 3)
	{
		for (int i = 0; i < m_dimB; i++)
		{
			if (checkTriangleBoundaries(m_verticesBinA[i], m_verticesA, 0) == 7)
			{
				m_verticesBinB[0] = m_verticesBinB[i];
				m_verticesBinA[0] = m_verticesBinA[i];
				m_dimB = 1;
				return;
			}
		}
	}

	const int numEdgesA = (m_dimA == 3) * 2 + 1;
	const int numEdgesB = (m_dimB == 3) * 2 + 1;
	hkReal bestDistance = HK_REAL_MAX;
	int bestA = 0;
	int bestB = bestA;
	for (int a = 0; a < numEdgesA; a++)
	{
		for (int b = 0; b < numEdgesB; b++)
		{
			hkVector4 edgeA; edgeA.setSub4(m_verticesA[hkCollideTriangleUtil::vertexToEdgeLut[a + 2]], m_verticesA[a]);
			hkVector4 edgeB; edgeB.setSub4(m_verticesBinA[hkCollideTriangleUtil::vertexToEdgeLut[b + 2]], m_verticesBinA[b]);
			hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
			hkCollideTriangleUtil::closestLineSegLineSeg(m_verticesA[a], edgeA, m_verticesBinA[b], edgeB, result);
			if (result.m_distanceSquared < bestDistance)
			{
				bestDistance = result.m_distanceSquared;
				bestA = a;
				bestB = b;
			}
		}
	}
	if (numEdgesA == 3)
	{
		m_dimA--;
		m_verticesA[hkCollideTriangleUtil::vertexToEdgeLut[bestA]] = m_verticesA[m_dimA];
	}
	if (numEdgesB == 3)
	{
		m_dimB--;
		const int drop = hkCollideTriangleUtil::vertexToEdgeLut[bestB];
		m_verticesBinB[drop] = m_verticesBinB[m_dimB];
		m_verticesBinA[drop] = m_verticesBinA[m_dimB];
	}
}

// Name src: OR PDB; only caller hk4dGskCollideCalcToi. Turns a GSK feature (dimA, dimB vertices.
// FUNCTION PC1.2.1 0x0093BA20 XB1.2.1 ? PC1.2 0x00793D40 PC1.1 0x0082E950 PC1.0 0x0082E8D0 XB1.0 ?.
// Turns a GSK feature (dimA, dimB vertices of A and B, in A space) into the separating plane: point-point uses the vertex difference
// unless it is nearly perpendicular to the previous normal, point-triangle and triangle-point use the oriented triangle normal,
// edge-edge the edges' cross product unless they are nearly parallel, and the remaining cases keep the previous normal. w holds the
// plane distance; pointOut the point on A.
extern "C" void HK_CALL hkGskRecalcContactInternal(const hkVector4* verticesA, const hkVector4* verticesB, int dimA, int dimB, const hkVector4& prevNormal, hkVector4& pointOut, hkVector4& planeOut)
{
	hkSimdReal triangleDistance;
	switch ((dimA << 3) | dimB)
	{
	case (1 << 3) | 1:
	{
		hkVector4 diff; diff.setSub4(verticesA[0], verticesB[0]);
		planeOut = diff;
		hkReal distance;
		if (hkReal(prevNormal.dot3(diff)) * 1000.0f < hkReal(diff.lengthSquared3()))
		{
			distance = diff.dot3(prevNormal);
			planeOut = prevNormal;
		}
		else
		{
			distance = planeOut.normalizeWithLength3();
		}
		planeOut(3) = distance;
		pointOut = verticesA[0];
		return;
	}
	case (1 << 3) | 2:
	{
		hkVector4 diff; diff.setSub4(verticesA[0], verticesB[0]);
		hkVector4 n; n = prevNormal;
		planeOut = n;
		planeOut(3) = n.dot3(diff);
		pointOut = verticesA[0];
		return;
	}
	case (2 << 3) | 1:
	{
		hkVector4 diff; diff.setSub4(verticesB[0], verticesA[0]);
		hkVector4 n; n = prevNormal;
		planeOut = n;
		const hkSimdReal d = n.dot3(diff);
		pointOut = verticesB[0];
		pointOut.subMul4(d, planeOut);
		planeOut(3) = -hkReal(d);
		return;
	}
	case (1 << 3) | 3:
	{
		hkVector4 e0; e0.setSub4(verticesB[2], verticesB[1]);
		hkVector4 e1; e1.setSub4(verticesB[0], verticesB[2]);
		hkVector4 n; n.setCross(e0, e1);
		const hkSimdReal inv = n.lengthInverse3();
		planeOut = n;
		if (hkMath::isNegative(n.dot3(prevNormal)))
		{
			planeOut.setNeg4(n);
		}
		planeOut.mul4(inv);
		hkVector4 diff; diff.setSub4(verticesA[0], verticesB[0]);
		triangleDistance = diff.dot3(planeOut);
		pointOut = verticesA[0];
		planeOut(3) = triangleDistance;
		return;
	}
	case (3 << 3) | 1:
	{
		hkVector4 e0; e0.setSub4(verticesA[2], verticesA[1]);
		hkVector4 e1; e1.setSub4(verticesA[0], verticesA[2]);
		hkVector4 n; n.setCross(e0, e1);
		const hkSimdReal inv = n.lengthInverse3();
		planeOut = n;
		if (hkMath::isNegative(n.dot3(prevNormal)))
		{
			planeOut.setNeg4(n);
		}
		planeOut.mul4(inv);
		hkVector4 diff; diff.setSub4(verticesB[0], verticesA[0]);
		triangleDistance = diff.dot3(planeOut);
		pointOut = verticesB[0];
		pointOut.subMul4(triangleDistance, planeOut);
		planeOut(3) = -hkReal(triangleDistance);
		return;
	}
	case (2 << 3) | 2:
	{
		hkVector4 dA; dA.setSub4(verticesA[1], verticesA[0]);
		hkVector4 dB; dB.setSub4(verticesB[1], verticesB[0]);
		hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
		hkCollideTriangleUtil::closestLineSegLineSeg(verticesA[0], dA, verticesB[0], dB, result);
		hkVector4 n; n.setCross(dA, dB);
		hkVector4 sqB; sqB.setMul4(dB, dB);
		hkVector4 sum; sum.setMul4(dA, dA); sum.add4(sqB);
		const hkReal lenSum = sum.horizontalAdd3();
		const hkReal len2 = n.lengthSquared3();
		planeOut = n;
		if (len2 * 0.001f > lenSum * lenSum)
		{
			if (hkMath::isNegative(n.dot3(prevNormal)))
			{
				planeOut.setNeg4(n);
			}
			planeOut.normalize3();
		}
		else
		{
			planeOut = prevNormal;
		}
		hkVector4 diff; diff.setSub4(verticesA[0], verticesB[0]);
		const hkSimdReal w = diff.dot3(planeOut);
		pointOut = result.m_closestPointA;
		planeOut(3) = w;
		return;
	}
	}
}

extern const hkQuadReal hkQuadReal1111;

// Type location src: inferred.
struct hk4dGskTolerances
{
	hkReal m_toiSeparation;  // +0x00. Name src: inferred
	hkReal m_minSeparation;  // +0x04. Name src: inferred
	hkReal m_minSafeDeltaRt;  // +0x08. Name src: inferred
	hkReal m_minToiDeltaTime;  // +0x0C. Name src: inferred
	hkReal m_toiAccuracy;  // +0x10. Name src: inferred
};

/* the per-time matrices hk4dGskCollideInitMatrices fills (0x110 bytes; only the plane and the moving point are read here) */
// Type location src: inferred.
struct hk4dGskCollideMatrices
{
	hkTransform m_wTa;  // +0x00. Name src: FNV PDB
	hkTransform m_wTb;  // +0x40. Name src: FNV PDB
	hkTransform m_aTb;  // +0x80. Name src: FNV PDB
	hkVector4 m_plane;  // +0xC0. Name src: FNV PDB
	hkVector4 m_pointOnPlane;  // +0xD0. Name src: FNV PDB
	hkVector4 m_linearVel;  // +0xE0. Name src: FNV PDB
	hkVector4 m_angularVel[2];  // +0xF0. Name src: FNV PDB
};

// Type location src: inferred.
struct hk4dGskVertexCollidePointsOutput
{
	hkReal m_Rtoi;  // +0x00. Name src: inferred
};

// The 3.1 input record ( ; member names inferred from use in hk4dGskCollideInitMatrices and
// hk4dGskCollidePointsWithPlane). Vertex w components cache the last distance. Name src: TDU PDB.
// Type location src: inferred.
struct hk4dGskVertexCollidePointsInput
{
	const hkMotionState* m_motionA;  // +0x00. Name src: inferred
	const hkMotionState* m_motionB;  // +0x04. Name src: inferred
	hkVector4* m_vertices;  // +0x08. Name src: inferred
	int m_numVertices;  // +0x0C. Name src: inferred
	int m_pad10;  // +0x10. Name src: inferred
	hkReal m_planeDistance;  // +0x14. Name src: inferred
	hkReal m_maxAccel;  // +0x18. Name src: inferred
	hkReal m_invMaxAccel;  // +0x1C. Name src: inferred
	hkVector4 m_planeNormalB;  // +0x20. Name src: inferred
	hkVector4 m_pointOnPlaneB;  // +0x30. Name src: inferred
	const hkStepInfo* m_stepInfo;  // +0x40. Name src: inferred
	hkReal m_maxSeparatingVelocity;  // +0x44. Name src: inferred
	int m_pad48[2];  // +0x48. Name src: inferred
	hkVector4 m_linearVelocity;  // +0x50. Name src: inferred
	hkVector4 m_angularVelocity[2];  // +0x60. Name src: inferred
	hkReal m_startRt;  // +0x80. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093D670 XB1.2.1 0x82867538 PC1.2 0x00795990 PC1.1 0x008305A0 PC1.0 0x00830520 XB1.0 ?.
void HK_CALL hk4dGskCollideInitMatrices(const hk4dGskVertexCollidePointsInput& input, hkReal time, hk4dGskCollideMatrices& matricesOut)
{
	const hkStepInfo& stepInfo = *input.m_stepInfo;
	const hkReal tAddOn = time * stepInfo.m_deltaTime;
	hkSweptTransformUtil::lerp2Ha(input.m_motionA->getSweptTransform(), stepInfo.m_startTime, tAddOn, matricesOut.m_wTa);
	hkSweptTransformUtil::lerp2Ha(input.m_motionB->getSweptTransform(), stepInfo.m_startTime, tAddOn, matricesOut.m_wTb);
	matricesOut.m_aTb.setMulInverseMul(matricesOut.m_wTa, matricesOut.m_wTb);
	matricesOut.m_plane.setRotatedDir(matricesOut.m_aTb.getRotation(), input.m_planeNormalB);
	matricesOut.m_pointOnPlane.setTransformedPos(matricesOut.m_aTb, input.m_pointOnPlaneB);
	matricesOut.m_plane(3) = -input.m_planeDistance;

	hkVector4 angularVel[2];
	const hkVector4& centerA = input.m_motionA->getSweptTransform().m_centerOfMassLocal;
	hkVector4Util::rotateInversePoints(matricesOut.m_wTa.getRotation(), input.m_angularVelocity, 2, angularVel);
	matricesOut.m_angularVel[0].setSub4(angularVel[1], angularVel[0]);
	matricesOut.m_angularVel[1].setTransformedPos(matricesOut.m_aTb, input.m_motionB->getSweptTransform().m_centerOfMassLocal);
	hkVector4 arm;
	arm.setSub4(matricesOut.m_angularVel[1], centerA);
	matricesOut.m_linearVel.setRotatedInverseDir(matricesOut.m_wTa.getRotation(), input.m_linearVelocity);
	hkVector4 cross;
	cross.setCross(arm, angularVel[0]);
	matricesOut.m_linearVel.sub4(cross);
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x0093D820 XB1.2.1 ? PC1.2 0x00795B40 PC1.1 0x00830750 PC1.0 0x008306D0 XB1.0 ?.
// deltaAngles, t). Projected relative velocity of a contact point onto the normal: the linear part plus each
// body's angular part, with the angular terms scaled up by 1.2 / down by 1/1.2 to stay conservative.
static hkReal hk4dGskCalcPointVelocityAssumingAngularVelError(const hkMotionState* msA, const hkMotionState* msB, const hkVector4& separatingPoint, const hkVector4& separatingNormal, const hkVector4& linearTimInfo, const hkVector4* deltaAngles, hkReal t)
{
	hkVector4 negLinear;
	negLinear.setNeg4(linearTimInfo);
	hkReal velocity = negLinear.dot3(separatingNormal);

	hkVector4 centerA;
	hkSweptTransformUtil::calcCenterOfMassAt(*msA, t, centerA);
	hkVector4 armA;
	armA.setSub4(separatingPoint, centerA);
	hkVector4 crossA;
	crossA.setCross(deltaAngles[0], armA);
	const hkReal projA = crossA.dot3(separatingNormal);
	velocity += (projA <= 0.0f) ? projA * 1.2f : projA * 0.8333333f;

	hkVector4 centerB;
	hkSweptTransformUtil::calcCenterOfMassAt(*msB, t, centerB);
	hkVector4 armB;
	armB.setSub4(separatingPoint, centerB);
	hkVector4 crossB;
	crossB.setCross(deltaAngles[1], armB);
	const hkReal projB = crossB.dot3(separatingNormal);
	return velocity - ((projB >= 0.0f) ? projB * 1.2f : projB * 0.8333333f);
}

// Name src: TDU PDB. Regula-falsi refinement (at most 10 steps, the step fraction clamped to.
// FUNCTION PC1.2.1 0x0093D9D0 XB1.2.1 0x828676D0 PC1.2 0x00795CF0 PC1.1 0x00830900 PC1.0 0x00830880 XB1.0 ?.
// Regula-falsi refinement (at most 10 steps, the step fraction clamped to
// [0.1, 0.9]) of the time the point reaches the target distance from the moving plane; keeps the earliest toi in the output.
hkReal HK_CALL hk4dGskCollidePointWithPlaneFinal(const hk4dGskVertexCollidePointsInput& input, const hk4dGskTolerances& tolerances, const hkVector4& point, hkReal t0, hkReal t1, hkReal dist0, hkReal dist1, hkReal unused, hk4dGskVertexCollidePointsOutput& output)
{
	hkReal time = t0;
	const hkReal accuracy = tolerances.m_toiAccuracy * 0.25f;
	for (int i = 0; i < 10; i++)
	{
		if (dist0 <= tolerances.m_toiSeparation) break;
		const hkReal diff = dist1 - dist0;
		if (diff > -accuracy) break;
		hkReal f = (tolerances.m_toiSeparation - dist0) / diff;
		if (!(f > 0.1f)) f = 0.1f;
		else if (!(f < 0.9f)) f = 0.9f;
		time = (1.0f - f) * t0 + f * t1;
		hk4dGskCollideMatrices matrices;
		hk4dGskCollideInitMatrices(input, time, matrices);
		hkVector4 rel;
		rel.setSub4(point, matrices.m_pointOnPlane);
		const hkReal dist = matrices.m_plane.dot4xyz1(rel);
		if (fabs(dist - tolerances.m_toiSeparation) < accuracy) break;
		if (dist < tolerances.m_toiSeparation)
		{
			dist1 = dist;
			t1 = time;
		}
		else
		{
			dist0 = dist;
			t0 = time;
		}
	}
	if (time < output.m_Rtoi) output.m_Rtoi = time;
	return time;
}

// Name src: OR PDB. Conservative advancement of a vertex set against the moving plane: per step,.
// FUNCTION PC1.2.1 0x0093DB40 XB1.2.1 0x82867848 PC1.2 0x00795E60 PC1.1 0x00830A70 PC1.0 0x008309F0 XB1.0 ?.
// Conservative advancement of a vertex set against the moving plane: per step,
// vertices that can reach the plane before the current toi are either refined (already penetrating) or moved to the front, where
// their safe advancement time bounds the next step.
extern "C" void HK_CALL hk4dGskCollidePointsWithPlane(const hk4dGskVertexCollidePointsInput& input, const hk4dGskTolerances& tolerances, hk4dGskVertexCollidePointsOutput& output)
{
	hkReal time = input.m_startRt;
	hkReal toi = 1.0f;
	hkReal lastTime = time;
	for (;;)
	{
		hk4dGskCollideMatrices m;
		hk4dGskCollideInitMatrices(input, time, m);
		const hkReal deltaTime = toi - time;
		const hkReal maxDist = deltaTime * input.m_maxSeparatingVelocity;
		hkVector4* v = input.m_vertices;
		hkVector4* front = v;
		hkReal nextTime = toi;
		for (int i = input.m_numVertices - 1; i >= 0; i--, v++)
		{
			hkVector4 rel; rel.setSub4(*v, m.m_pointOnPlane);
			const hkReal dist = m.m_plane.dot4xyz1(rel);
			if (maxDist + tolerances.m_toiSeparation < dist)
			{
				continue;
			}
			hkVector4 arm; arm.setSub4(*v, m.m_angularVel[1]);
			hkVector4 vel; vel.setCross(arm, m.m_angularVel[0]);
			vel.sub4(m.m_linearVel);
			const hkReal velocity = vel.dot3(m.m_plane);
			if ((dist - tolerances.m_toiSeparation) + velocity * deltaTime > deltaTime * input.m_maxAccel * deltaTime * 0.5f)
			{
				continue;
			}
			if (dist < tolerances.m_toiSeparation)
			{
				const hkReal lastDist = (*v)(3);
				toi = hk4dGskCollidePointWithPlaneFinal(input, tolerances, *v, lastTime, time, lastDist, dist, velocity, output);
			}
			else
			{
				hkVector4 t = *v;
				*v = *front;
				*front = t;
				(*front)(3) = dist;
				front++;
				hkReal d = (dist - tolerances.m_minSeparation) * input.m_invMaxAccel;
				d = d + d;
				if (!(d > deltaTime * deltaTime))
				{
					hkReal d2 = (tolerances.m_toiSeparation - tolerances.m_minSeparation) * input.m_invMaxAccel;
					d2 = d2 + d2;
					hkReal step = hkMath::sqrt(d);
					if (velocity >= 0.0f)
					{
						const hkReal v2 = velocity * input.m_invMaxAccel;
						step = v2 + v2 + step;
					}
					else
					{
						const hkReal v2 = -(velocity * input.m_invMaxAccel);
						if (v2 > step) step = v2;
					}
					if (!(step > deltaTime))
					{
						step = hkMath::sqrt(d2) + step;
						const hkReal minSafe = tolerances.m_minSafeDeltaRt;
						if (!(step > minSafe))
						{
							step = minSafe;
						}
						const hkReal t2 = step + time;
						if (!(nextTime < t2))
						{
							nextTime = t2;
						}
					}
				}
			}
		}
		if (time > toi|| (time == nextTime && time >= toi))
		{
			return;
		}
		lastTime = time;
		time = nextTime;
	}
}

/* hkGsk.cpp */
extern "C" void HK_CALL hkGskRecalcContactInternal(const hkVector4* verticesA, const hkVector4* verticesB, int dimA, int dimB, const hkVector4& prevNormal, hkVector4& pointOut, hkVector4& planeOut);

// Name src: TH1 PDB. Holds the 0x93D820 call: a call in the scope of CalcToi (with its direct vector locals) drops the eax register param.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Worst-case projected velocity of the contact point: the angular-error estimate, a separating result counts as zero.
static inline hkReal hk4dGskCalcWorstCaseProjectedVelocity(const hkMotionState* msA, const hkMotionState* msB, const hkVector4& separatingPoint, const hkVector4& separatingNormal, const hkVector4& linearTimInfo, const hkVector4* deltaAngles, hkReal t)
{
	hkReal velocity = hk4dGskCalcPointVelocityAssumingAngularVelError(msA, msB, separatingPoint, separatingNormal, linearTimInfo, deltaAngles, t);
	return hkMath::min2(0.0f, velocity);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093DE40 XB1.2.1 0x82867AA8 PC1.2 0x00796160 PC1.1 0x00830D70 PC1.0 0x00830CF0 XB1.0 ?.
// Conservative advancement of the two convex bodies over the step. Each step advances by the time the separating
// distance can safely close at the current separating velocity (vertex based through hk4dGskCollidePointsWithPlane when
// rotation dominates), re-evaluates the closest features at the new time and rebuilds the plane. Once the distance is
// within the toi separation the time is refined by regula falsi (at most 10 steps) and the toi is offered to the
// contact manager; an accepted toi is written to the output.
extern "C" void HK_CALL hk4dGskCollideCalcToi(const hkAgent3ProcessInput& input, hkReal allowedPenetration, hkReal minSeparation, hkReal toiSeparation, hkGskCache& cache, hkVector4& separatingNormal, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN_LIST("Toi", "setup");
	const hkCollisionQualityInfo* qi = input.m_input->m_collisionQualityInfo;
	hk4dGskTolerances tolerances;
	tolerances.m_toiAccuracy = allowedPenetration * qi->m_toiAccuracy;
	tolerances.m_minSeparation = minSeparation;
	tolerances.m_toiSeparation = toiSeparation;
	tolerances.m_minSafeDeltaRt = hkMath::max2(allowedPenetration * qi->m_minSafeDeltaTime, qi->m_minAbsoluteSafeDeltaTime) * input.m_input->m_stepInfo.m_invDeltaTime;
	tolerances.m_minToiDeltaTime = qi->m_minToiDeltaTime;

	const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
	const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(input.m_bodyB->getShape());
	const hkMotionState* msA = input.m_bodyA->getMotionState();
	const hkMotionState* msB = input.m_bodyB->getMotionState();

	hk4dGskVertexCollidePointsInput collideInput;
	collideInput.m_vertices = HK_NULL;
	const hkReal deltaTime = input.m_input->m_stepInfo.m_deltaTime;
	hkSweptTransformUtil::calcAngularTimInfo(*msA, *msB, deltaTime, collideInput.m_angularVelocity[0], collideInput.m_angularVelocity[1]);
	hkBool planeValid = false;
	hkBool vertexMode = false;
	int numIterations = 0;

	hkGsk gsk(&cache);
	shapeA->convertVertexIdsToVertices(cache.m_vertices, gsk.m_dimA, gsk.m_verticesA);
	shapeB->convertVertexIdsToVertices(cache.m_vertices + gsk.m_dimA, gsk.m_dimB, gsk.m_verticesBinB);

	const hkReal distTolerance = tolerances.m_toiAccuracy + toiSeparation;
	hkReal lastDist = separatingNormal(3);
	int needClosestFeature = 1;
	hkReal dist;
	hkReal currentRt = 0.0f;
	hkReal lastRt = 0.0f;
	hkVector4 lastNormal;
	for (;;)
	{
		dist = separatingNormal(3);
		if (dist <= distTolerance)
		{
			break;
		}
		const hkReal deltaRt = 1.0f - currentRt;
		if (deltaRt <= 0.0f)
		{
			goto END;
		}
		hkVector4 crossA; crossA.setCross(collideInput.m_angularVelocity[0], separatingNormal);
		hkVector4 crossB; crossB.setCross(collideInput.m_angularVelocity[1], separatingNormal);
		const hkReal rotationalVelocity = (msA->m_objectRadius * crossA.length3()) + (msB->m_objectRadius * crossB.length3());
		const hkReal linearVelocity = input.m_linearTimInfo.dot3(separatingNormal);
		const hkReal separatingVelocity = linearVelocity + rotationalVelocity;
		if (separatingVelocity <= 0.0f)
		{
			goto END;
		}
		if (separatingNormal(3) - separatingVelocity * deltaRt > minSeparation)
		{
			goto END;
		}
		hkReal safeDeltaRt = (separatingNormal(3) - minSeparation) / separatingVelocity;
		if (safeDeltaRt < 0.2f && !vertexMode && planeValid && linearVelocity * 10.0f < rotationalVelocity)
		{
			if (!collideInput.m_vertices)
			{
				const hkConvexShape* sA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
				const hkConvexShape* sB = static_cast<const hkConvexShape*>(input.m_bodyB->getShape());
				const hkMotionState* motionB = input.m_bodyB->getMotionState();
				const hkMotionState* motionA = input.m_bodyA->getMotionState();
				collideInput.m_motionB = motionB;
				collideInput.m_motionA = motionA;
				collideInput.m_planeDistance = sB->getRadius() + sA->getRadius();
				collideInput.m_stepInfo = &input.m_input->m_stepInfo;
				collideInput.m_linearVelocity = input.m_linearTimInfo;
				hkSphereRepShape::hkCollisionSpheresInfo info;
				sA->getCollisionSpheresInfo(info);
				collideInput.m_pad10 = info.m_numSpheres;
				collideInput.m_numVertices = info.m_numSpheres;
				collideInput.m_vertices = static_cast<hkVector4*>(hkThreadMemory::getInstance().allocateStack(info.m_numSpheres * sizeof(hkSphere)));
				sA->getCollisionSpheres(reinterpret_cast<hkSphere*>(collideInput.m_vertices));
				collideInput.m_maxAccel = collideInput.m_angularVelocity[1](3) * motionB->m_objectRadius * collideInput.m_angularVelocity[1](3)
					+ collideInput.m_angularVelocity[0](3) * motionA->m_objectRadius * collideInput.m_angularVelocity[0](3);
				collideInput.m_invMaxAccel = 1.0f / (collideInput.m_maxAccel + HK_REAL_EPSILON);
			}
			collideInput.m_startRt = currentRt;
			collideInput.m_maxSeparatingVelocity = separatingVelocity;
			HK_TIMER_SPLIT_LIST("plane");
			hk4dGskVertexCollidePointsOutput collideOutput;
			collideOutput.m_Rtoi = 1.0f;
			hk4dGskCollidePointsWithPlane(collideInput, tolerances, collideOutput);
			const hkReal vertexDeltaRt = collideOutput.m_Rtoi - currentRt;
			if (vertexDeltaRt < safeDeltaRt + safeDeltaRt)
			{
				vertexMode = true;
			}
			else
			{
				safeDeltaRt = vertexDeltaRt;
			}
		}
		if (safeDeltaRt + currentRt >= 1.0f)
		{
			goto END;
		}
		lastRt = currentRt;
		if (tolerances.m_minSafeDeltaRt > safeDeltaRt)
		{
			safeDeltaRt = tolerances.m_minSafeDeltaRt;
		}
		currentRt = safeDeltaRt + currentRt;
		if (!(currentRt < 1.0f))
		{
			currentRt = 1.0f;
		}
		lastDist = separatingNormal(3);
		lastNormal = separatingNormal;
		{
			HK_TIMER_SPLIT_LIST("sepNormal");
			const hkStepInfo& stepInfo = input.m_input->m_stepInfo;
			const hkReal t = currentRt * stepInfo.m_deltaTime;
			hkTransform tA;
			hkTransform tB;
			hkSweptTransformUtil::lerp2Ha(msA->getSweptTransform(), stepInfo.m_startTime, t, tA);
			hkSweptTransformUtil::lerp2Ha(msB->getSweptTransform(), stepInfo.m_startTime, t, tB);
			numIterations++;
			{
				hkTransform aTb; aTb.setMulInverseMul(tA, tB);
				hkVector4 normalInA;
				gsk.getClosestFeature(shapeA, shapeB, aTb, normalInA);
				separatingNormal._setRotatedDir(tA.getRotation(), normalInA);
				hkVector4 pointInA;
				if (gsk.m_dimA == 1)
				{
					pointInA = gsk.m_verticesA[0];
				}
				else if (gsk.m_dimB == 1)
				{
					pointInA = gsk.m_verticesBinA[0];
					pointInA.addMul4(normalInA.getSimdAt(3), normalInA);
				}
				else
				{
					pointInA = gsk.m_closestLineLineResult.m_closestPointA;
				}
				pointInA.subMul4(normalInA.getSimdAt(3), normalInA);
				collideInput.m_pointOnPlaneB._setTransformedInversePos(aTb, pointInA);
				separatingNormal(3) = normalInA(3) - shapeA->getRadius() - shapeB->getRadius();
			}
			needClosestFeature = gsk.m_featureChange;
			planeValid = true;
			collideInput.m_planeNormalB._setRotatedInverseDir(tB.getRotation(), separatingNormal);
		}
	}

	HK_TIMER_SPLIT_LIST("final");
	{
		hkReal curDist = dist;
		hkReal prevDist = lastDist;
		hkReal curRt = currentRt;
		hkReal prevRt = lastRt;
		int updateFeature = needClosestFeature;
		const hkReal radiusSum = static_cast<const hkConvexShape*>(input.m_bodyA->getShape())->getRadius() + static_cast<const hkConvexShape*>(input.m_bodyB->getShape())->getRadius();
		const hkReal slope = (dist - lastDist) / (currentRt - lastRt);
		const hkReal negAccuracy = -tolerances.m_toiAccuracy;
		hkReal rt;
		hkReal planeDist;
		hkTransform tA;
		hkTransform tB;
		hkVector4 plane;
		hkVector4 point;
		for (int i = 0; i < 10; i++)
		{
			hkBool withinAccuracy;
			hkReal diff = curDist - prevDist;
			if (diff > negAccuracy)
			{
				diff = 0.5f;
				curRt = prevRt;
			}
			if (fabs(curDist - toiSeparation) < tolerances.m_toiAccuracy)
			{
				withinAccuracy = true;
				updateFeature = 0;
				rt = curRt;
			}
			else
			{
				withinAccuracy = false;
				hkReal f = (toiSeparation - prevDist) / diff;
				if (!(f > 0.1f)) f = 0.1f;
				else if (!(f < 0.9f)) f = 0.9f;
				rt = (1.0f - f) * prevRt + f * curRt;
			}
			const hkStepInfo& stepInfo = input.m_input->m_stepInfo;
			const hkReal t = rt * stepInfo.m_deltaTime;
			hkSweptTransformUtil::lerp2Ha(input.m_bodyA->getMotionState()->getSweptTransform(), stepInfo.m_startTime, t, tA);
			hkSweptTransformUtil::lerp2Ha(input.m_bodyB->getMotionState()->getSweptTransform(), stepInfo.m_startTime, t, tB);
			hkTransform aTb; aTb.setMulInverseMul(tA, tB);
			if (updateFeature)
			{
				gsk.getClosestFeature(static_cast<const hkConvexShape*>(input.m_bodyA->getShape()), static_cast<const hkConvexShape*>(input.m_bodyB->getShape()), aTb, plane);
				if (gsk.m_dimA == 1)
				{
					point = gsk.m_verticesA[0];
				}
				else if (gsk.m_dimB == 1)
				{
					point = gsk.m_verticesBinA[0];
					point.addMul4(plane.getSimdAt(3), plane);
				}
				else
				{
					point = gsk.m_closestLineLineResult.m_closestPointA;
				}
			}
			else
			{
				hkVector4Util::transformPoints(aTb, gsk.m_verticesBinB, gsk.m_dimB, gsk.m_verticesBinA);
				hkVector4 prevNormal; prevNormal._setRotatedInverseDir(tA.getRotation(), lastNormal);
				hkGskRecalcContactInternal(gsk.m_verticesA, gsk.m_verticesBinA, gsk.m_dimA, gsk.m_dimB, prevNormal, point, plane);
			}
			planeDist = plane(3) - radiusSum;
			if (fabs(planeDist - toiSeparation) < tolerances.m_toiAccuracy || withinAccuracy || prevRt == curRt)
			{
				break;
			}
			if (planeDist < toiSeparation)
			{
				curDist = planeDist;
				curRt = rt;
			}
			else
			{
				prevDist = planeDist;
				prevRt = rt;
			}
		}

		const hkStepInfo& stepInfo = input.m_input->m_stepInfo;
		hkReal toiDeltaTime = rt * stepInfo.m_deltaTime;
		if (!(toiDeltaTime > tolerances.m_minToiDeltaTime))
		{
			toiDeltaTime = tolerances.m_minToiDeltaTime;
		}
		const hkReal toi = toiDeltaTime + stepInfo.m_startTime;
		if (toi < output.m_toi && stepInfo.m_endTime - tolerances.m_minToiDeltaTime > toi)
		{
			const hkConvexShape* sA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
			hkVector4 pointWorld; pointWorld.setTransformedPos(tA, point);
			hkContactPoint contact;
			contact.getSeparatingNormal().setRotatedDir(tA.getRotation(), plane);
			contact.getPosition().setAddMul4(pointWorld, contact.getSeparatingNormal(), -sA->getRadius() - planeDist);
			contact.getSeparatingNormal()(3) = planeDist;

			const hkCdBody* bodyB = input.m_bodyB;
			const hkCdBody* bodyA = input.m_bodyA;
			const hkMotionState* mA = bodyA->getMotionState();
			const hkMotionState* mB = bodyB->getMotionState();
			hkVector4 centerA;
			hkSweptTransformUtil::calcCenterOfMassAt(*mA, toi, centerA);
			hkVector4 armA; armA.setSub4(contact.getPosition(), centerA);
			hkVector4 centerB;
			hkSweptTransformUtil::calcCenterOfMassAt(*mB, toi, centerB);
			hkVector4 armB; armB.setSub4(contact.getPosition(), centerB);
			hkVector4 velB; velB.setCross(collideInput.m_angularVelocity[1], armB);
			hkVector4 velA; velA.setCross(collideInput.m_angularVelocity[0], armA);
			hkVector4 rel; rel.setNeg4(input.m_linearTimInfo);
			rel.add4(velA);
			rel.sub4(velB);
			hkReal velocity = rel.dot3(contact.getSeparatingNormal());
			if (slope < velocity)
			{
				if (velocity * 1.2f < slope)
				{
					velocity = slope;
				}
				else
				{
					velocity = hk4dGskCalcWorstCaseProjectedVelocity(mA, mB, contact.getPosition(), contact.getSeparatingNormal(), input.m_linearTimInfo, collideInput.m_angularVelocity, toi);
				}
			}
			velocity *= stepInfo.m_invDeltaTime;
			hkContactPointMaterial material;
			if (input.m_contactMgr->addToi(*bodyA, *bodyB, *input.m_input, contact, toi, velocity, material) == hkContactMgr::TOI_ACCEPT)
			{
				output.m_toiSeperatingVelocity = velocity;
				output.m_toiContactPoint = contact;
				output.m_toi = toi;
				output.m_toiMaterial = material;
			}
		}
	}
END:
	if (collideInput.m_vertices)
	{
		hkThreadMemory::getInstance().deallocateStack(collideInput.m_vertices);
	}
	HK_MONITOR_ADD_VALUE("numIter", float(numIterations), HK_MONITOR_TYPE_INT);
	gsk.exitAndExportCache(cache);
	HK_TIMER_END_LIST();
}

/* Writes the ids of a shape's simplex vertices to the cache: the largest id first, the others following it in their
   cyclic order, so a simplex found again compares equal. */

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093B660 XB1.2.1 ? PC1.2 0x00793980 PC1.1 0x0082E590 PC1.0 0x0082E510 XB1.0 ?.
void hkGsk::exitAndExportCacheImpl(hkGskCache& cache)
{
	cache.m_dimA = (hkInt8)m_dimA;
	cache.m_dimB = (hkInt8)m_dimB;
	{
		hkUint16 a = *(const hkUint16*)&m_verticesA[0](3);
		if (m_dimA >= 2)
		{
			hkUint16 b = *(const hkUint16*)&m_verticesA[1](3);
			int rotations = 0;
			if (b > a)
			{
				hkUint16 t = b; b = a; a = t;
				rotations = 1;
			}
			if (m_dimA > 2)
			{
				hkUint16 c = *(const hkUint16*)&m_verticesA[2](3);
				if (c > a)
				{
					hkUint16 t = c; c = a; a = t;
					rotations++;
				}
				if (rotations == 1)
				{
					hkUint16 t = c; c = b; b = t;
				}
				cache.m_vertices[2] = c;
			}
			cache.m_vertices[1] = b;
		}
		cache.m_vertices[0] = a;
	}
	{
		hkUint16 a = *(const hkUint16*)&m_verticesBinB[0](3);
		if (m_dimB >= 2)
		{
			hkUint16 b = *(const hkUint16*)&m_verticesBinB[1](3);
			int rotations = 0;
			if (b > a)
			{
				hkUint16 t = b; b = a; a = t;
				rotations = 1;
			}
			if (m_dimB > 2)
			{
				hkUint16 c = *(const hkUint16*)&m_verticesBinB[2](3);
				if (c > a)
				{
					hkUint16 t = c; c = a; a = t;
					rotations++;
				}
				if (rotations == 1)
				{
					hkUint16 t = c; c = b; b = t;
				}
				(cache.m_vertices + m_dimA)[2] = c;
			}
			(cache.m_vertices + m_dimA)[1] = b;
		}
		(cache.m_vertices + m_dimA)[0] = a;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093B740 XB1.2.1 ? PC1.2 0x00793A60 PC1.1 0x0082E670 PC1.0 0x0082E5F0 XB1.0 ?.
void hkGsk::convertFeatureToClosestDistance(const hkVector4& feature, hkGskOut& out)
{
	out.m_distance = feature(3);
	out.m_normalInA = feature;
	if (m_dimA == 1)
	{
		out.m_pointAinA = m_verticesA[0];
		out.m_featureWeight = 1.0f;
	}
	else if (m_dimB == 1)
	{
		hkVector4 distance;
		distance.setBroadcast(feature, 3);
		out.m_pointAinA.setAddMul4(m_verticesBinA[0], out.m_normalInA, hkSimdReal(distance.getQuad()));
		out.m_featureWeight = 0.0f;
	}
	else
	{
		out.m_pointAinA = m_closestLineLineResult.m_closestPointA;
		out.m_featureWeight = 0.5f;
	}
}
