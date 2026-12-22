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
  let a = bend_v(40u + i * 8u);
  let b = bend_v(44u + i * 8u);
  let x = p.x - a.x;
  return vec3f(a.x + a.z + x * b.y - p.y * b.z, b.x + x * b.z + p.y * b.y, p.z + a.w);
}
fn bend_drift(p: vec3f, count: u32, gap: f32) -> vec3f {
  var d0 = 1e30;
  var d1 = 1e30;
  var i0 = 0u;
  var i1 = 0u;
  for (var i = 0u; i < count; i++) {
    let c = vec2f(bend_f(40u + i * 8u), bend_f(41u + i * 8u));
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
  let focus = bend_v(24u);  // xyz, bowl radius (0 = level)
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
  let q = vec4f(p, 1.0);
  return vec3f(dot(bend_v(12u), q), dot(bend_v(16u), q), dot(bend_v(20u), q));
}
)""";
} // namespace aurora::gx
