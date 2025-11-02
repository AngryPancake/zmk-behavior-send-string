/*
 * Compatibility shim for <syscalls/character_map.h>
 * Provides a simple inline wrapper that calls z_impl_character_map_codepoint_to_binding()
 * defined in include/zmk/character_map.h so builds that don't use Zephyr's syscall
 * generation still compile.
 *
 * This is intentionally minimal — if you later enable Zephyr syscall generation
 * for this API, remove this shim.
 */

#ifndef ZMK_SYSCALLS_CHARACTER_MAP_H
#define ZMK_SYSCALLS_CHARACTER_MAP_H

/* The real types (struct device, uint32_t, struct zmk_behavior_binding)
 * are declared in the header that includes this shim, so just forward to the
 * z_impl_ implementation that the header provides.
 */
static inline int character_map_codepoint_to_binding(const struct device *charmap,
                                                     uint32_t codepoint,
                                                     struct zmk_behavior_binding *binding)
{
    return z_impl_character_map_codepoint_to_binding(charmap, codepoint, binding);
}

#endif /* ZMK_SYSCALLS_CHARACTER_MAP_H */
