#!/usr/bin/env bash
# Demostración ELF en anfitrión, no compilación Xtensa.
set -eu
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
for variant in base const data bss; do
  case "$variant" in
    base) decl=''; expr='return 0;';;
    const) decl='const signed char pesos[16384]={1,2,3};'; expr='return ((const volatile signed char*)pesos)[0];';;
    data) decl='signed char pesos[16384]={1,2,3};'; expr='return ((volatile signed char*)pesos)[0];';;
    bss) decl='signed char pesos[16384];'; expr='return ((volatile signed char*)pesos)[0];';;
  esac
  printf '%s\nint main(void){%s}\n' "$decl" "$expr" > "$work/$variant.c"
  gcc -O2 "$work/$variant.c" -o "$work/$variant"
  echo "=== $variant (anfitrión) ==="
  size -A "$work/$variant" | grep -E '^\.(rodata|data|bss) '
  nm -S "$work/$variant" | grep ' pesos$' || true
done
