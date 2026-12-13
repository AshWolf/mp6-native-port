#include <assert.h>
#include <math.h>
#include <dolphin/mtx.h>
#include <dolphin/ppc_math.h>

#ifndef NDEBUG
#include <stdint.h>
#include <stdio.h>

/* MP6 port: the SDK's debug build asserts on a zero-length vector in
 * VECNormalize. Retail games ran the release SDK, which has no check, and
 * several hit it (MP4 m441 and m421, MP6 m644), so debug builds log the case
 * here and carry on with exactly what the release path computes (the same
 * expression as below: NaN for a zero vector). Release builds (NDEBUG) have
 * neither the check nor this log. Each distinct call stack is logged once
 * (up to 16 per function), then a running count at every power of two from
 * 1024. On Windows it also prints the caller stack; the addresses resolve
 * with llvm-symbolizer --obj=mp6native.exe <address> (exe+ is the RVA). */
typedef struct {
  const char* name;
  unsigned long count;
  int numSeen;
  uintptr_t seen[16];
} VecZeroMagLog;

#if defined(_WIN32)
extern char __ImageBase;
__declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long framesToSkip,
                                                                         unsigned long framesToCapture,
                                                                         void** backTrace,
                                                                         unsigned long* backTraceHash);
#endif

static void vec_zero_mag_warn(VecZeroMagLog* log, void* caller, const Vec* src) {
  uintptr_t key = (uintptr_t)caller;
  int i;
#if defined(_WIN32)
  void* frames[5];
  unsigned long hash = 0;
  /* Skip this function; frames[0] is the VECNormalize variant itself. */
  unsigned short numFrames = RtlCaptureStackBackTrace(1, 5, frames, &hash);
  if (numFrames > 1) {
    key = hash;
  }
#endif

  log->count++;
  for (i = 0; i < log->numSeen; i++) {
    if (log->seen[i] == key) {
      break;
    }
  }
  if (i == log->numSeen && log->numSeen < 16) {
    log->seen[log->numSeen++] = key;
    fprintf(stderr,
            "[AURORA WARN] %s(): zero magnitude vector (%g, %g, %g), caller %p; "
            "continuing as release builds do (result NaN), logged once per call stack\n",
            log->name, src->x, src->y, src->z, caller);
#if defined(_WIN32)
    fprintf(stderr, "[AURORA WARN]   stack:");
    for (i = 1; i < numFrames; i++) {
      fprintf(stderr, " %p (exe+0x%llx)", frames[i],
              (unsigned long long)((uintptr_t)frames[i] - (uintptr_t)&__ImageBase));
    }
    fprintf(stderr, "\n");
#endif
    return;
  }
  if (log->count >= 1024 && (log->count & (log->count - 1)) == 0) {
    fprintf(stderr, "[AURORA WARN] %s(): %lu zero magnitude vectors so far\n", log->name, log->count);
  }
}
#endif

void C_VECAdd(const Vec* a, const Vec* b, Vec* ab) {
  assert(a && "VECAdd():  NULL VecPtr 'a' ");
  assert(b && "VECAdd():  NULL VecPtr 'b' ");
  assert(ab && "VECAdd():  NULL VecPtr 'ab' ");
  ab->x = a->x + b->x;
  ab->y = a->y + b->y;
  ab->z = a->z + b->z;
}

void C_VECSubtract(const Vec* a, const Vec* b, Vec* a_b) {
  assert(a && "VECSubtract():  NULL VecPtr 'a' ");
  assert(b && "VECSubtract():  NULL VecPtr 'b' ");
  assert(a_b && "VECSubtract():  NULL VecPtr 'a_b' ");
  a_b->x = a->x - b->x;
  a_b->y = a->y - b->y;
  a_b->z = a->z - b->z;
}

void C_VECScale(const Vec* src, Vec* dst, f32 scale) {
  assert(src && "VECScale():  NULL VecPtr 'src' ");
  assert(dst && "VECScale():  NULL VecPtr 'dst' ");
  dst->x = (src->x * scale);
  dst->y = (src->y * scale);
  dst->z = (src->z * scale);
}

void C_VECNormalize(const Vec* src, Vec* unit) {
  f32 mag;

  assert(src && "VECNormalize():  NULL VecPtr 'src' ");
  assert(unit && "VECNormalize():  NULL VecPtr 'unit' ");

  mag = (src->z * src->z) + ((src->x * src->x) + (src->y * src->y));
#ifndef NDEBUG
  if (0.0f == mag) {
    static VecZeroMagLog log = {"C_VECNormalize"};
    vec_zero_mag_warn(&log, __builtin_return_address(0), src);
  }
#endif

  mag = 1.0f/ sqrtf(mag);
  unit->x = src->x * mag;
  unit->y = src->y * mag;
  unit->z = src->z * mag;
}

void PSVECNormalize(const Vec* src, Vec* unit) {
  f32 sqsum;
  f32 rsqrt;

  assert(src && "VECNormalize():  NULL VecPtr 'src' ");
  assert(unit && "VECNormalize():  NULL VecPtr 'unit' ");

  sqsum = (src->z * src->z + src->x * src->x) + src->y * src->y;
#ifndef NDEBUG
  if (0.0f == sqsum) {
    static VecZeroMagLog log = {"PSVECNormalize"};
    vec_zero_mag_warn(&log, __builtin_return_address(0), src);
  }
#endif

  rsqrt = ppc_rsqrte(sqsum);
  unit->x = src->x * rsqrt;
  unit->y = src->y * rsqrt;
  unit->z = src->z * rsqrt;
}

f32 C_VECSquareMag(const Vec* v) {
  f32 sqmag;

  assert(v && "VECMag():  NULL VecPtr 'v' ");

  sqmag = v->z * v->z + ((v->x * v->x) + (v->y * v->y));
  return sqmag;
}

f32 PSVECSquareMag(const Vec* v) {
  assert(v && "VECMag():  NULL VecPtr 'v' ");
  return (v->z * v->z + v->x * v->x) + v->y * v->y;
}

f32 C_VECMag(const Vec* v) {
  return sqrtf(C_VECSquareMag(v));
}

f32 PSVECMag(const Vec* v) {
  f32 sqmag;
  sqmag = PSVECSquareMag(v);
  if (sqmag == 0.0f) {
    return 0.0f;
  }
  return sqmag * ppc_rsqrte(sqmag);
}

f32 C_VECDotProduct(const Vec* a, const Vec* b) {
  f32 dot;

  assert(a && "VECDotProduct():  NULL VecPtr 'a' ");
  assert(b && "VECDotProduct():  NULL VecPtr 'b' ");
  dot = (a->z * b->z) + ((a->x * b->x) + (a->y * b->y));
  return dot;
}

void C_VECCrossProduct(const Vec* a, const Vec* b, Vec* axb) {
  Vec vTmp;

  assert(a && "VECCrossProduct():  NULL VecPtr 'a' ");
  assert(b && "VECCrossProduct():  NULL VecPtr 'b' ");
  assert(axb && "VECCrossProduct():  NULL VecPtr 'axb' ");

  vTmp.x = (a->y * b->z) - (a->z * b->y);
  vTmp.y = (a->z * b->x) - (a->x * b->z);
  vTmp.z = (a->x * b->y) - (a->y * b->x);
  axb->x = vTmp.x;
  axb->y = vTmp.y;
  axb->z = vTmp.z;
}

void C_VECHalfAngle(const Vec* a, const Vec* b, Vec* half) {
  Vec aTmp;
  Vec bTmp;
  Vec hTmp;

  assert(a && "VECHalfAngle():  NULL VecPtr 'a' ");
  assert(b && "VECHalfAngle():  NULL VecPtr 'b' ");
  assert(half && "VECHalfAngle():  NULL VecPtr 'half' ");

  aTmp.x = -a->x;
  aTmp.y = -a->y;
  aTmp.z = -a->z;
  bTmp.x = -b->x;
  bTmp.y = -b->y;
  bTmp.z = -b->z;

  VECNormalize(&aTmp, &aTmp);
  VECNormalize(&bTmp, &bTmp);
  VECAdd(&aTmp, &bTmp, &hTmp);

  if (VECDotProduct(&hTmp, &hTmp) > 0.0f) {
    VECNormalize(&hTmp, half);
    return;
  }
  *half = hTmp;
}

void C_VECReflect(const Vec* src, const Vec* normal, Vec* dst) {
  f32 cosA;
  Vec uI;
  Vec uN;

  assert(src && "VECReflect():  NULL VecPtr 'src' ");
  assert(normal && "VECReflect():  NULL VecPtr 'normal' ");
  assert(dst && "VECReflect():  NULL VecPtr 'dst' ");

  uI.x = -src->x;
  uI.y = -src->y;
  uI.z = -src->z;

  VECNormalize(&uI, &uI);
  VECNormalize(normal, &uN);

  cosA = VECDotProduct(&uI, &uN);
  dst->x = (2.0f * uN.x * cosA) - uI.x;
  dst->y = (2.0f * uN.y * cosA) - uI.y;
  dst->z = (2.0f * uN.z * cosA) - uI.z;
  VECNormalize(dst, dst);
}

f32 C_VECSquareDistance(const Vec* a, const Vec* b) {
  Vec diff;

  diff.x = a->x - b->x;
  diff.y = a->y - b->y;
  diff.z = a->z - b->z;
  return (diff.z * diff.z) + ((diff.x * diff.x) + (diff.y * diff.y));
}

f32 PSVECSquareDistance(const Vec* a, const Vec* b) {
  f32 dx = a->x - b->x;
  f32 dy = a->y - b->y;
  f32 dz = a->z - b->z;
  return (dx * dx + dy * dy) + dz * dz;
}

f32 C_VECDistance(const Vec* a, const Vec* b) {
  return sqrtf(C_VECSquareDistance(a, b));
}

f32 PSVECDistance(const Vec* a, const Vec* b) {
  f32 sqdist;
  sqdist = PSVECSquareDistance(a, b);
  if (sqdist == 0.0f) {
    return 0.0f;
  }
  return sqdist * ppc_rsqrte(sqdist);
}
