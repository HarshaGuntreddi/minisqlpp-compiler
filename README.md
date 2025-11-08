# minisqlpp-compiler

what this is

sql-subset compiler in c++20, in one flat folder

hand rolled ll(1) parser  
ast + symbol table + semantic checks  
logical plan ir that can:
- interpret on csv / in-memory rows
- emit vendor sql (oracle / sqlite style) via pluggable backends

basic optimizer:
- projection pushdown
- selection pushdown
- constant folding
- tiny predicate simplifier

extras to look like a real compiler toy:

- cmake build
- header / impl split but all in this directory
- backend registry so adding postgres / mysql emitters is trivial
- yaml / json config ready (hook only)
- catch2 / gtest ready (no heavy tests dumped here)
