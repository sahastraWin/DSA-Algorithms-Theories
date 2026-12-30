<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/banner-dark.svg">
  <img src="docs/images/banner-light.svg" alt="DSA Pattern Visualizer. Watch a pattern run, then write it yourself." width="100%">
</picture>

<br><br>

![C++ programs](https://img.shields.io/badge/C%2B%2B_programs-677-6a3fd0?style=flat-square)
![PDF notes](https://img.shields.io/badge/PDF_notes-35-1a6fb0?style=flat-square)
![Topics](https://img.shields.io/badge/topics-16-17805a?style=flat-square)
![Next.js](https://img.shields.io/badge/Next.js-16-1d1b26?style=flat-square&logo=nextdotjs&logoColor=white)
![TypeScript](https://img.shields.io/badge/TypeScript-5-3178c6?style=flat-square&logo=typescript&logoColor=white)

[**Run it**](#run-it) · [**Features**](#features) · [**Notes and programs**](#notes-and-programs) · [**Roadmap**](#roadmap) · [**Cheat sheet**](#cheat-sheet) · [**How it works**](#how-it-works)

</div>

<br>

A study desk for data structures and algorithms. Pick a program, watch every line run on real values, read the theory beside it, then write it from memory and check your answer.

<div align="center">
  <img src="docs/images/dry-run.gif" alt="Merge sort running line by line, with the array, variables and call stack updating at each step" width="100%">
</div>

## Features

| | |
|:--|:--|
| **Real dry runs** | The site compiles the C++ file and records what each line did. Nothing on screen is scripted by hand. |
| **Views for each structure** | Arrays, matrices, linked lists, trees, graphs, tries, heaps and recursion each get their own drawing. |
| **Step any way you like** | Play, step back, step over a call, or click a line number to jump to the next time it runs. |
| **Practice mode** | Write the functions, fill the gaps or start from scratch. **Check** compares your output, and **Dry run mine** animates your own code. |
| **Notes that match the code** | The notes read their programs from the `.cpp` files, so the site always shows the current version. |

<table>
  <tr>
    <td width="50%"><img src="docs/images/tree-chalkboard.webp" alt="A tree traversal in the Chalkboard theme"><br><b>Visualize</b>, in the Chalkboard theme</td>
    <td width="50%"><img src="docs/images/practice-paper.webp" alt="Practice mode for merge sort in the Paper theme"><br><b>Practice</b>, in the Paper theme</td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/images/notes-paper.webp" alt="The graph theory note with its roadmap diagram"><br><b>Read</b> the notes with diagrams and an outline</td>
    <td width="50%"><img src="docs/images/home-midnight.webp" alt="The home page in the Midnight theme"><br><b>Pick</b> a topic, in the Midnight theme</td>
  </tr>
</table>

## Run it

You need:

- [Node.js](https://nodejs.org) 24 or newer
- **g++ 8 or newer**. The newest one found is used, including the one bundled with CLion.
- [Git LFS](https://git-lfs.com), because the PDFs are stored with it

```bash
git lfs install
git clone https://github.com/sahastraWin/DSA-Algorithms-Theories.git
cd DSA-Algorithms-Theories
npm install
npm run dev
```

Open **http://localhost:3000**. For faster pages, run `npm run build` once and then `npm start`.

> [!IMPORTANT]
> The site compiles and runs the code you type, so it only answers on your own computer. Do not host it publicly.

It has been built and tested on Windows 11.

<details>
<summary><b>Keyboard shortcuts</b></summary>

<br>

| Key | Action |
|:--|:--|
| <kbd>Ctrl</kbd> <kbd>K</kbd> | Search every program |
| <kbd>→</kbd> <kbd>←</kbd> | Next or previous step |
| <kbd>Shift</kbd> <kbd>→</kbd> | Step over a function call |
| <kbd>Space</kbd> | Play or pause |
| <kbd>Home</kbd> <kbd>End</kbd> | First or last step |

</details>

## Notes and programs

You can read the notes without installing the site. Open one and, if GitHub does not show a preview, use its download button. **Theory** explains the ideas and patterns, and **Algorithms** holds the programs.

### Linear Data Structures

[All of these notes in one PDF](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Linear%20Data%20Structure.pdf)

| Topic | Programs | Theory | Algorithms |
|:--|--:|:--|:--|
| **Array** | [18](DSA%20Patterns/Array) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Array/Array.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Array/Array-Algorithms.pdf) |
| **String** | [56](DSA%20Patterns/String) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/String/String.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/String/String-Algorithms.pdf) |
| **Linked List** | [15](DSA%20Patterns/LL) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/LL/LL.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/LL/LL-Algorithms.pdf) |
| **Stack & Queue** | [40](DSA%20Patterns/Stack%20and%20Queue) | [Stacks](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Stack%20and%20Queues/Stack.pdf) · [Queues](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Stack%20and%20Queues/Queue.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Linear%20Data%20Structures/Stack%20and%20Queues/SQ-Algorithms.pdf) |

### Algorithmic Techniques & Math

[All of these notes in one PDF](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Algorithms%20Technique%20%26%20Maths.pdf)

| Topic | Programs | Theory | Algorithms |
|:--|--:|:--|:--|
| **Binary Search** | [24](DSA%20Patterns/Binary%20Search) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/BS/BS.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/BS/BS-Algorithms.pdf) |
| **Sorting** | [17](DSA%20Patterns/Sorting) | In the Algorithms note | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Sorting/Sorting%20Algorithms.pdf) |
| **Recursion & Backtracking** | [31](DSA%20Patterns/Recursion%20and%20Backtracking) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Recursion%20and%20Backtracking/Recursion%20%26%20Backtracking.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Recursion%20and%20Backtracking/Recursion-Algorithms.pdf) |
| **Bit Manipulation** | [28](DSA%20Patterns/Bit%20Manipulation) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Bit-Manipulation/Bit-Manipulation.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Bit-Manipulation/Algorithms.pdf) |
| **Maths** | [42](DSA%20Patterns/Maths) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Maths/Maths.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Maths/Maths-Algorithms.pdf) |
| **Greedy** | [33](DSA%20Patterns/Greedy) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Greedy/Greedy.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/Greedy/Greedy-Algorithms.pdf) |
| **Dynamic Programming** | [176](DSA%20Patterns/DP) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/DP/DP.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Algorithmic%20Techniques%20%26%20Math/DP/DP-Algorithms.pdf) |

### Non-Linear Data Structures

[All of these notes in one PDF](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Non-Linear%20Data%20Structure.pdf)

| Topic | Programs | Theory | Algorithms |
|:--|--:|:--|:--|
| **Tree** | [37](DSA%20Patterns/Tree) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Tree/Tree.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Tree/Tree-Algorithms.pdf) |
| **Heap** | [21](DSA%20Patterns/Heap) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Heaps/Heaps.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Heaps/Heaps-Algorithms.pdf) |
| **Trie** | [25](DSA%20Patterns/Tries) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Tries/Tries.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Tries/Tries-Algorithms.pdf) |
| **Graph** | [34](DSA%20Patterns/Graph) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Graph/Graph.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Graph/Graph-Algorithms.pdf) |
| **Fenwick & Segment Tree** | [27](DSA%20Patterns/FSTrees) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Fenwick%20and%20Segment%20Tree/F%26STree.pdf) | [Read](DSA%20Theory%20and%20Algorithms/Non-Linear%20Data%20Structures/Fenwick%20and%20Segment%20Tree/F%26STree-Algorithms.pdf) |

Another [53 short templates](DSA%20Patterns/Templates) cover DP, trees and graphs.

## Roadmap

```mermaid
flowchart LR
    A["<b>1. Foundations</b><br/>Array, String<br/>Maths, Bits"] --> B["<b>2. Core structures</b><br/>Linked List, Stack, Queue<br/>Sorting, Binary Search"]
    B --> C["<b>3. Recursion</b><br/>Backtracking, Trees<br/>Heaps, Tries"]
    C --> D["<b>4. Optimization</b><br/>Greedy<br/>Dynamic Programming"]
    D --> E["<b>5. Advanced</b><br/>Graphs, Fenwick<br/>Segment Tree"]
```

For each topic: read the theory, watch two or three programs, then write them in Practice mode.

## Cheat sheet

<details>
<summary><b>Data structure operations</b> (average case)</summary>

<br>

| Structure | Access | Search | Insert | Delete |
|:--|:-:|:-:|:-:|:-:|
| Array | `O(1)` | `O(n)` | `O(n)` | `O(n)` |
| Linked list | `O(n)` | `O(n)` | `O(1)` * | `O(1)` * |
| Stack or queue | `O(n)` | `O(n)` | `O(1)` | `O(1)` |
| Hash table | n/a | `O(1)` | `O(1)` | `O(1)` |
| Balanced BST | `O(log n)` | `O(log n)` | `O(log n)` | `O(log n)` |
| Binary heap | n/a | `O(n)` | `O(1)` | `O(log n)` |
| Trie | n/a | `O(L)` | `O(L)` | `O(L)` |

\* when the position is already known. `L` is the key length. A single heap insert is `O(log n)` in the worst case.

</details>

<details>
<summary><b>Sorting algorithms</b></summary>

<br>

| Algorithm | Best | Average | Worst | Space | Stable |
|:--|:-:|:-:|:-:|:-:|:-:|
| Bubble | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Yes |
| Insertion | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Yes |
| Selection | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | No |
| Merge | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Yes |
| Quick | `O(n log n)` | `O(n log n)` | `O(n²)` | `O(log n)` | No |
| Heap | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | No |

</details>

<details>
<summary><b>Graph algorithms</b></summary>

<br>

| Algorithm | Use it for | Time |
|:--|:--|:-:|
| BFS, DFS | Traversal | `O(V + E)` |
| Topological sort | Ordering a DAG | `O(V + E)` |
| Dijkstra with a min-heap | Shortest paths, no negative weights | `O((V + E) log V)` |
| Bellman-Ford | Shortest paths with negative weights | `O(V · E)` |
| Floyd-Warshall | Shortest paths between all pairs | `O(V³)` |
| Kruskal, Prim with a heap | Minimum spanning tree | `O(E log V)` |

</details>

## How it works

```mermaid
flowchart LR
    F["C++ file"] --> I["Add recording calls"] --> G["Compile with g++ and run"] --> R["Recorded steps"] --> V["Animation, table and call tree"]
    F --> N["Notes on the site"]
    F --> P["PDF notes"]
```

```text
DSA Patterns/                 the C++ programs, one folder per topic
DSA Theory and Algorithms/    the PDF notes, built from the notes and programs
content/notes/                the text of the notes
data/                         titles, tips and sample input
src/                          the site
tracer/                       the C++ header that records a run
scripts/                      tests and the PDF builder
```

A recording stops after 1,500 steps. For longer programs, use **Record** to follow a single function.

### Add or change a program

1. Save a `.cpp` file in `DSA Patterns`, for example `Graph/Exercises/23_my_idea.cpp`. The site picks it up within a few seconds.
2. If it reads input, add a sample to `data/stdin.json`.
3. Run `npm run notes:pdf` to update the PDFs. This also needs Python with [Playwright](https://playwright.dev/python/).

| Command | What it does |
|:--|:--|
| `npm run notes:check` | Lists the PDFs that are older than the code or notes |
| `npm run notes:pdf` | Rebuilds those PDFs |
| `npm test` | Records every program and compares its output with a normal run |
| `npm run test:views` | Draws sampled steps of every program to find broken views |

## Contributing

Corrections, clearer explanations and new programs are welcome. Open an issue, or fork the repository and send a pull request.

<div align="center">
<br>

Made by [**Sahastrajeet Hardaha**](https://github.com/sahastraWin)

<sub>If it helped you, a star helps others find it.</sub>

</div>
