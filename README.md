# CSE231s – Complex Matrix Calculator

C++ Matrix Operations program supporting real and complex `float` matrices up to **100×100** with operators: `+`, `-`, `*`, `^`, `T`, `D`, `I`, `/`.

## Folder Structure

```text
CSE231s-Matrix-Project/
├── .github/
│   └── copilot-instructions.md   # Shared GitHub Copilot project rules
├── include/                      # Header files (Complex.h, Matrix.h)
├── src/                          # Implementation files & main.cpp
├── tests/                        # Individual test_*.cpp mains & test cases
├── docs/
│   └── task_distribution.md      # Team roles, IDs, assumptions & Copilot log
└── README.md
```

## Team Git Workflow

1. **Clone the repository:**
   ```bash
   git clone https://github.com/haneen-mansour/CSE231s-Matrix-Project.git
   cd CSE231s-Matrix-Project
   ```
2. **Create your own branch** (do not commit directly to `main`):
   ```bash
   git checkout -b feat/<your-module>
   ```
3. **Commit & push your work:**
   ```bash
   git add .
   git commit -m "Describe your change"
   git push -u origin feat/<your-module>
   ```
4. **Open a Pull Request on GitHub** to merge into `main` once your `test_*.cpp` passes.
5. **Sync with `main`** whenever a teammate merges:
   ```bash
   git checkout main
   git pull origin main
   git checkout feat/<your-module>
   git merge main
   ```
