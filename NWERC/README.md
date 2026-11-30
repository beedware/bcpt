# NWERC problem sets

Published samples are organized by year and problem letter, for example
`2026/A/1.in` and `2026/A/1.out`.
Copy the root `Makefile` into a problem directory to run the samples against
your solution. These are sample tests, not the full judge data.

- For 2025 and 2026, the files come from the official contest packages. Earlier
  samples were transcribed from the problem booklets.
- Interactive problems without standalone samples have a note instead of test
  files. Multi-pass problems require the contest judge protocol. Some problems
  accept multiple valid outputs or numeric tolerances, so a local exact diff
  is not always a judge verdict.
- The 1989 and 1995 booklets contain only A–D. The 2008 booklet does not include
  problem G.

## Interactive and multi-pass practice

Each problem has its own `interact.py`. Run it from the problem directory
instead of using `make … run`.
For example, from `NWERC/2022/G`:

```sh
python3 interact.py --trace -- python3 -u main.py
```

Or build your C++ solution with `make cpp` and pass `./main.cpp.out` after
`--`. Flush stdout after each query. `--trace` prints the conversation,
`--sample N` selects a built-in case, and `--timeout SECONDS` changes the
per-reply or per-pass timeout.

Use `--case FILE.json` to supply your own case:

| Problem | JSON case format                                                | Local judge limitations                                    |
| ------- | --------------------------------------------------------------- | ---------------------------------------------------------- |
| 2020/D  | Ball coordinates, e.g. `[[4,3],[5,5]]`                          |                                                            |
| 2021/A  | A test password, e.g. `"Hunter2"`                               | Protocol smoke test only; replies use fixed timing.        |
| 2021/B  | An even deck size, e.g. `100000`, or a deck such as `[1,2,1,2]` | One case per run; `--seed N` controls the shuffle.         |
| 2022/G  | Light states, e.g. `[0,1,1]`                                    | Starts at the first carriage.                              |
| 2023/L  | `{"size":7,"ships":[[1,3,"V"],[6,2,"H"]]}`                      | Ships have fixed positions rather than adaptive placement. |
| 2024/H  | Function values, e.g. `[4,3,5,2,4,6]` for inputs 1 through 6    |                                                            |
| 2025/H | Room layouts, e.g. `[[".#.#"],[".#."]]` | Checks that the second move restores each sampled room, not every possible layout. |
| 2026/I | Alice's and Bob's messages, e.g. `["0101","000111"]` | Uses zero shifts by default. `--seed N` tests a reproducible pair of random shifts. |

For example, from `NWERC/2026/I`:

```sh
python3 interact.py --trace --seed 42 -- ./main.cpp.out
```

## Problem booklets

| Edition | PDF source                                                                            |
| ------- | ------------------------------------------------------------------------------------- |
| 1989    | https://archive.algo.is/icpc/nwerc/1989/problemset.pdf                                |
| 1992    | https://archive.algo.is/icpc/nwerc/1992/problemset.pdf                                |
| 1993    | https://archive.algo.is/icpc/nwerc/1993/problemset.pdf                                |
| 1994    | https://archive.algo.is/icpc/nwerc/1994/problemset.pdf                                |
| 1995    | https://archive.algo.is/icpc/nwerc/1995/problemset.pdf                                |
| 1996    | https://archive.algo.is/icpc/nwerc/1996/problemset.pdf                                |
| 1997    | https://archive.algo.is/icpc/nwerc/1997/ek97.pdf                                      |
| 1998    | https://archive.algo.is/icpc/nwerc/1998/ek98.pdf                                      |
| 1999    | https://archive.algo.is/icpc/nwerc/1999/ek99.pdf                                      |
| 2000    | https://archive.algo.is/icpc/nwerc/2000/ek00.pdf                                      |
| 2001    | https://archive.algo.is/icpc/nwerc/2001/ek01.pdf                                      |
| 2002    | https://archive.algo.is/icpc/nwerc/2002/Problem.pdf                                   |
| 2003    | https://archive.algo.is/icpc/nwerc/2003/Problemset_NWERC2003.pdf                      |
| 2004    | https://archive.algo.is/icpc/nwerc/2004/Problemset_NWERC2004.pdf                      |
| 2005    | https://www.csc.kth.se/contest/nwerc/2005/results/nwerc05.pdf                         |
| 2006    | https://www.csc.kth.se/contest/nwerc/2006/problems/nwerc06.pdf                        |
| 2007    | https://archive.algo.is/icpc/nwerc/2007/nwerc07-problemset.pdf                        |
| 2008    | https://archive.algo.is/icpc/nwerc/2008/nwerc08-problemset.pdf                        |
| 2009    | https://archive.algo.is/icpc/nwerc/2009/nwerc09.pdf                                   |
| 2010    | https://archive.algo.is/icpc/nwerc/2010/nwerc2010-problemset.pdf                      |
| 2011    | https://archive.algo.is/icpc/nwerc/2011/nwerc2011-problemset_2.pdf                    |
| 2012    | https://2012.nwerc.eu/media/NWERC_2012_ProblemSet_FINAL.pdf                           |
| 2013    | https://2013.nwerc.eu/media/filer_public/2013/11/24/nwerc_2013_problemset_contest.pdf |
| 2014    | https://archive.algo.is/icpc/nwerc/2014/nwerc2014problems.pdf                         |
| 2015    | https://archive.algo.is/icpc/nwerc/2015/nwerc2015problems.pdf                         |
| 2016    | https://archive.algo.is/icpc/nwerc/2016/nwerc2016problems.pdf                         |
| 2017    | https://archive.algo.is/icpc/nwerc/2017/nwerc2017problems.pdf                         |
| 2018    | https://archive.algo.is/icpc/nwerc/2018/nwerc2018problems.pdf                         |
| 2019    | https://archive.algo.is/icpc/nwerc/2019/nwerc2019problems.pdf                         |
| 2020    | https://2020.nwerc.eu/files/nwerc2020problems.pdf                                     |
| 2021    | https://2021.nwerc.eu/files/nwerc2021problems.pdf                                     |
| 2022    | https://2022.nwerc.eu/main/problem-set.pdf                                            |
| 2023    | https://2023.nwerc.eu/main/problem-set.pdf                                            |
| 2024    | https://2024.nwerc.eu/main/problem-set.pdf                                            |
| 2025    | https://2025.nwerc.eu/problem-set.pdf                                                 |
| 2026    | https://2026.nwerc.eu/nwerc2026-problemset.pdf                                        |
