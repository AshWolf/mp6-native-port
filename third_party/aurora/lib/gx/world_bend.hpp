#pragma once
#include <string_view>

// World bend (GXSetWorldBend): one vertex-stage function shared by the generated shaders and the
// ubershader. The parameter block lives in the frame's vertex storage; ubuf.pad.x is its word index
// plus one, 0 = off. Block layout: include/dolphin/gx/GXAurora.h.
namespace aurora::gx {
inline constexpr std::string_view WorldBendWgsl = R"""(
fn bend_f(i: u32) -> f32 { return bitcast<f32>(vbuf[ubuf.pad.x - 1u + i]); }
fn bend_v(i: u32) -> vec4f { return vec4f(bend_f(i), bend_f(i + 1u), bend_f(i + 2u), bend_f(i + 3u)); }
fn bend_carry(i: u32, p: vec3f) -> vec3f {
  let a = bend_v(64u + i * 8u);
  let b = bend_v(68u + i * 8u);
  let x = p.x - a.x;
  return vec3f(a.x + a.z + x * b.y - p.y * b.z, b.x + x * b.z + p.y * b.y, p.z + a.w);
}
// One cell of the grid: up to three islands and how much the point belongs to the second and the third.
fn bend_mix(w: u32, p: vec3f) -> vec3f {
  let b = f32((w >> 15u) & 255u) / 255.0;
  let c = f32((w >> 23u) & 255u) / 255.0;
  var o = bend_carry(w & 31u, p) * (1.0 - b - c);
  if (b > 0.0) { o += bend_carry((w >> 5u) & 31u, p) * b; }
  if (c > 0.0) { o += bend_carry((w >> 10u) & 31u, p) * c; }
  return o;
}
fn bend_grid(p: vec3f) -> vec3f {
  let grid = bend_v(57u);  // corner x z, cell, cells a row; then rows
  var at = p.xz;           // things that move in one piece are asked about at their own place
  if (ubuf.pad.y != 0u) { at = vec2f(f32(ubuf.pad.y >> 16u), f32(ubuf.pad.y & 0xffffu)) - 32768.0; }
  let size = vec2f(grid.w, bend_f(61u));
  let q = clamp((at - grid.xy) / grid.z - 0.5, vec2f(0.0), size - 1.001);
  let c = vec2u(floor(q));
  let f = fract(q);
  let row = u32(grid.w);
  let i = vbuf[ubuf.pad.x - 1u + 56u] - 1u + c.x + c.y * row;
  let w = vec4u(vbuf[i], vbuf[i + 1u], vbuf[i + row], vbuf[i + row + 1u]);
  if (all(w == w.xxxx)) { return bend_mix(w.x, p); }
  return mix(mix(bend_mix(w.x, p), bend_mix(w.y, p), f.x), mix(bend_mix(w.z, p), bend_mix(w.w, p), f.x), f.y);
}
fn bend_drift(p: vec3f, count: u32, gap: f32) -> vec3f {
  if (bend_f(60u) > 0.0) { return bend_grid(p); }
  var d0 = 1e30;
  var d1 = 1e30;
  var i0 = 0u;
  var i1 = 0u;
  for (var i = 0u; i < count; i++) {
    let c = vec2f(bend_f(64u + i * 8u), bend_f(65u + i * 8u));
    let d = distance(p.xz, c);
    if (d < d0) { d1 = d0; i1 = i0; d0 = d; i0 = i; } else if (d < d1) { d1 = d; i1 = i; }
  }
  let u = clamp(1.0 - (d1 - d0) / gap, 0.0, 1.0);
  return mix(bend_carry(i0, p), bend_carry(i1, p), 0.5 * u * u * (3.0 - 2.0 * u));
}
fn world_bend(v: vec3f) -> vec3f {
  if (ubuf.pad.x == 0u) { return v; }
  let h = vec4f(v, 1.0);
  var p = vec3f(dot(bend_v(0u), h), dot(bend_v(4u), h), dot(bend_v(8u), h));
  let focus = bend_v(24u);  // the bowl's middle, its radius (0 = level)
  let cfg = bend_v(28u);    // level zone, island amount, gap, island count
  let home = bend_v(32u);   // where the islands carry the focus; w = largest angle
  if (cfg.y > 0.0) { p = mix(p, bend_drift(p, u32(cfg.w), cfg.z) - home.xyz, cfg.y); }
  if (focus.w > 0.0) {
    let away = vec2f(p.x - focus.x, max(focus.z - p.z, 0.0));
    let r = length(away);
    if (r > cfg.x) {
      let a = min((r - cfg.x) / focus.w, home.w);
      // Anything taller than the bowl's middle would come out inside out on the far side: up the wall,
      // heights over 0.3 radii are squeezed to stay under 0.55.
      var high = p.y - focus.y;
      let tall = (high - 0.3 * focus.w) / (0.25 * focus.w);
      if (tall > 0.0) {
        high = mix(high, focus.w * (0.55 - 0.25 * exp(-tall)), clamp((r - cfg.x) / (0.5 * focus.w), 0.0, 1.0));
      }
      let arm = focus.w - high;
      let on = r - cfg.x - a * focus.w;  // past the largest angle the land runs straight on
      let reach = cfg.x + arm * sin(a) + on * cos(a);
      p = vec3f(focus.x + away.x / r * reach, focus.y + focus.w - arm * cos(a) + on * sin(a), p.z - away.y / r * (reach - r));
    }
  }
  let l = vec4f(p, 1.0);  // a bowl that stays put: the whole board turns until the camera's target is level
  p = vec3f(dot(bend_v(44u), l), dot(bend_v(48u), l), dot(bend_v(52u), l));
  // The page: the land past a crease along z swings up and over, its far part staying flat.
  let page = bend_v(36u);  // crease x, angle (its sign: which side swings), half the height it closes at, ground
  let turn = bend_v(40u);  // then everything turns about z (an angle) and shifts
  let side = sign(page.y);
  let s = side * (p.x - page.x);
  if (abs(page.y) > 0.005 && s > 0.0) {
    let bendlen = 3.14159265 * page.z;
    let r = bendlen / abs(page.y);
    let a = min(s, bendlen) / r;
    let on = max(s - bendlen, 0.0);
    var high = p.y - page.w;
    let tall = (high - 0.5 * page.z) / (0.4 * page.z);  // nothing taller than the gap it closes to
    if (tall > 0.0) {
      high = mix(high, page.z * (0.9 - 0.4 * exp(-tall)), clamp(s / bendlen, 0.0, 1.0) * abs(page.y) / 3.14159265);
    }
    p = vec3f(page.x + side * ((r - high) * sin(a) + on * cos(a)), page.w + r - (r - high) * cos(a) + on * sin(a), p.z);
  }
  p = vec3f(p.x * cos(turn.x) - p.y * sin(turn.x), p.x * sin(turn.x) + p.y * cos(turn.x), p.z) + turn.yzw;
  let q = vec4f(p, 1.0);
  return vec3f(dot(bend_v(12u), q), dot(bend_v(16u), q), dot(bend_v(20u), q));
}
)""";
} // namespace aurora::gx
