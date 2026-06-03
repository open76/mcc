## Summary

Describe the compiler behavior or infrastructure change.

## Area

- [ ] Driver
- [ ] Preprocessor
- [ ] Frontend/parser/sema
- [ ] Diagnostics
- [ ] Backend/codegen
- [ ] Target/ABI/runtime
- [ ] Tests/CI/docs

## Validation

Paste the commands you ran:

```sh
make
make test
make check
make smoke
```

For backend, runtime, driver or preprocessor changes:

```sh
make stage2
make ci
```

## Notes

Mention generated assembly changes, ABI impact, runtime helper impact or diagnostics output changes.
