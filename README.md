# 🧠 CustomAlloc

### A From-Scratch Implementation of `malloc`, `free`, and `realloc` in C

CustomAlloc is a **low-level memory allocator** written in C that re-implements the behavior of the standard C library functions `malloc`, `free`, and `realloc`.
The goal of this project was to **understand how dynamic memory management works under the hood** — including how memory blocks are structured, allocated, split, and merged inside the heap.

---

## 🚀 Project Overview

This project mimics how modern memory allocators manage the heap while maintaining simplicity for learning purposes.
All allocation, deallocation, and resizing operations are implemented manually, without using any system-provided `malloc` calls.

It was built as part of a **systems programming learning journey**, inspired by the *CS:APP Malloc Lab* at Carnegie Mellon University.

---

## ⚙️ Technical Highlights

✅ Manual heap management using `sbrk`
✅ Block metadata with **headers** and **footers**
✅ **Block splitting** when allocating smaller chunks
✅ **Coalescing** adjacent free blocks to reduce fragmentation
✅ **8-byte alignment** for portability
✅ Prologue and epilogue blocks for heap consistency

---

## 🧩 Memory Block Structure

Each block in the heap has the following structure:

```
| Header | Payload | Footer |
```

* **Header**: stores size and allocation status
* **Payload**: actual user data
* **Footer**: duplicates size and allocation status (used for coalescing)

Free blocks are merged when adjacent, ensuring efficient use of memory.

---

## 🧮 Example Heap Layout

```
| Prologue | Free Block | Allocated Block | Free Block | Epilogue |
```

Each transition between blocks is handled through pointer arithmetic and macros that compute neighboring block positions.

---

## 🧠 Key Learning Takeaways

Through this project, I explored:

* How operating systems and the C runtime manage the **heap segment**
* The internal logic behind `malloc`, `free`, and `realloc`
* **Fragmentation management**, **pointer arithmetic**, and **alignment strategies**
* How to implement and test **low-level system abstractions** safely and efficiently

This project deepened my understanding of **memory management, data alignment, and systems programming**, which are essential concepts for both **low-level software engineering** and **high-performance computing**.

---

## 🛠️ Build & Run

Clone the repository and run the included driver tests:

```bash
git clone https://github.com/YanKleiner/CustomAlloc.git
cd CustomAlloc
make
./mdriver -V
```

This runs the standard allocator test suite to validate correctness and performance.

---

## 📁 Project Structure

```
├── mm.c          # Core allocator implementation
├── mm.h          # Header definitions
├── memlib.c      # Simulated memory system
├── mdriver.c     # Test driver
└── README.md
```

---

## 🧩 Future Improvements

* Implement an **explicit free list** to improve allocation speed
* Add **segregated lists** for performance tuning
* Introduce **best-fit and next-fit strategies**
* Visualize heap usage for debugging and optimization

---

## 👤 Author

**Yan Kleiner**
Student at ETH Zürich
Passionate about Computer Systems, Quantitative Finance, and Machine Learning

[LinkedIn](https://www.linkedin.com/in/yankleiner) | [GitHub](https://github.com/YanKleiner)
