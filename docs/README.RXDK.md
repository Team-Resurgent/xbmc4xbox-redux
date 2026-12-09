# Original Xbox RXDK Build Guide

```bash
CCC_OVERRIDE_OPTIONS='# +-Wno-register' "$HOME/.local/share/rxdk/tools/Rxdk.Cli" build --project-root "$PWD" --configuration Debug --compile-only
```