# ArcN

ArcN is a small programming language I'm building from scratch in C++23, to learn how languages work. The lexer, parser and evaluator are all written by hand, with no parser generators or libraries.

It's a work in progress. Today it can parse functions, `if` and loops, and it can run expressions and variables.

## The end goal

ArcN should be able to run programs like this:

```
Point :: struct {
    x : i32,
    y : i32,
}

distance_squared :: (a : Point, b : Point) -> i32 {
    let dx = a.x - b.x;
    let dy = a.y - b.y;
    dx * dx + dy * dy
}

fib :: (n : i32) -> i32 {
    if n < 2 { n } else { fib(n - 1) + fib(n - 2) }
}

main :: () {
    let origin = Point { x: 0, y: 0 };
    let p = Point { x: 3, y: 4 };

    print(distance_squared(origin, p));
    print(fib(10));
}
```

The main ideas behind the syntax:

- **`name :: value` defines things.** Functions, structs and constants all use the same form, so there is no `fn` keyword.
- **Blocks and `if` are expressions.** The last line of a block, written without a `;`, is its value. That's why `fib` needs no `return`.
- **`return` is for leaving early.** `while`, `break`, `continue` and `return` are statements.
- **No `;` needed after a `}`** that ends an `if` or a block.

## Progress

| Feature | Parses | Runs |
| --- | :---: | :---: |
| Numbers, strings, arithmetic | ✅ | ✅ |
| Comparisons, `-x`, `!x` | ✅ | ✅ |
| `let` and assignment (`=`, `+=`, `-=`, `*=`, `/=`, `%=`) | ✅ | ✅ |
| Blocks | ✅ | ⬜ |
| `if` / `else if` / `else` | ✅ | ⬜ |
| `while`, `break`, `continue` | ✅ | ⬜ |
| Functions, calls, `return` | ✅ | ⬜ |
| `print` | ✅ | ⬜ |
| Arrays | ⬜ | ⬜ |
| Structs | ⬜ | ⬜ |
| Constants (`PI :: 3.14159;`) | ⬜ | ⬜ |
| First-class functions | ⬜ | ⬜ |

Types such as `x : i32` are parsed but not checked yet.

### Roadmap

1. Run blocks, `if` and `while`
2. Run functions, `return` and `print`, so that recursion and FizzBuzz work
3. Add arrays, structs, constants and first-class functions
4. Check types

### Ideas for later

None of these are decided: comments, `&&` and `||`, `for` loops, enums with `match`, methods, generics, `let mut`, and pipes (`5 |> double |> print`). There is a sketch of each in [`example/ideas`](example/ideas).

## Try it

You need CMake 4.2 or newer and a C++23 compiler. I build it with MSVC in CLion.

```
cmake -S . -B build
cmake --build build
```

Then pass the program a source file, for example one containing:

```
let x = 5;
x += 1;
x * 2;
```

ArcN prints the syntax tree first, then the value of each top-level expression:

```
Let x
  Number 5
Assign x
  Binary TT_PLUS
    Variable x
    Number 1
Expression
  Binary TT_STAR
    Variable x
    Number 2
=> 12
```

## How it works

```
source file → lexer → tokens → parser → syntax tree → evaluator → result
```

| Folder | What it does |
| --- | --- |
| [`lexer/`](lexer) | Turns text into tokens |
| [`parser/`](parser) | Turns tokens into a tree, using recursive descent |
| [`ast/`](ast) | Defines the tree and prints it |
| [`eval/`](eval) | Walks the tree and runs it |
| [`example/`](example) | Sample programs: `now` parses today, `next` is coming up, `ideas` is for later, and `errors` should fail |
