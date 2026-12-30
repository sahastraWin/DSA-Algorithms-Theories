void c() { /* ... */ }       // frame 3 pushed
void b() { c(); }            // frame 2 pushed
void a() { b(); }            // frame 1 pushed
int main() { a(); }          // frame 0 pushed

// Call stack at deepest point:
// ┌─────────────┐  ← top
// │  c()  frame │
// ├─────────────┤
// │  b()  frame │
// ├─────────────┤
// │  a()  frame │
// ├─────────────┤
// │ main() frame│
// └─────────────┘  ← bottom
