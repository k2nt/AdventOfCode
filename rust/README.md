# Rust Solutions

## Structure

```text
rust/
├── Cargo.toml          # Workspace (members = ["26", ...])
└── 26/
    ├── Cargo.toml      # Package: aoc26
    ├── 1.inp
    └── src/bin/
        ├── 1.rs
        └── 2.rs
```

- Open from `/rust` folder to enable `rust-analyzer`.
- **Add a new day:** Create `26/src/bin/<day>.rs` with `fn main()`. Cargo discovers it automatically.
- **Add a new year:** Create `<year>/Cargo.toml` (`name = "aoc<year>"`), put solutions in `<year>/src/bin/`, and add `"<year>"` to `members` in [Cargo.toml](./Cargo.toml).

## Run & Check

From `rust/`:

```sh
# Run day 1 with input file
cargo run -p aoc26 --bin 1 < 26/1.inp

# Run optimized build
cargo run --release -p aoc26 --bin 1 < 26/1.inp

# Check all solutions
cargo check --workspace --bins
```
