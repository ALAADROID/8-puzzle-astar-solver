# CENG307 – 8-Puzzle A* Search: Defense & Study Guide (دليل المراجعة والمناقشة)

---

## 1. ترتيب عمل البرنامج خطوة بخطوة (Execution Order & Why `exploredStates = 1`)

### الترتيب الدقيق داخل البرنامج:
1. **`main()`**: يحدد مصفوفة البداية `board[3][3]` ويطبعها على الشاشة.
2. **`isSolvable(board)`**: يفحص قابلية الحل عبر حساب **عدد الانعكاسات (Inversions)** للمربعات `1–8` (بعد تجاهل `0`):
   - إذا كان العدد **فردياً (Odd)** ← يُرجع `false` ويطبع `"Puzzle is NOT solvable!"` ولا يشغّل خوارزمية `A*` إطلاقاً.
   - إذا كان العدد **زوجياً (Even)** ← يكمل إلى الخطوة التالية.
3. **تشغيل مؤقت الوقت (`chrono::high_resolution_clock::now()`)** قبل استدعاء `aStar(board)` مباشرة.
4. **بداية `aStar(board)`**:
   - ينشئ عقدة البداية `start` حيث `start.g = 0` ويحسب `start.h = manhattanDistance(board)`.
   - يسجّل `bestG[boardKey(board)] = 0` ويدخل `start` في الـ `priority_queue` (`open`).
5. **حلقة `while (!open.empty())`**:
   - يسحب أفضل عقدة `current = selectNextState(open)` (الأقل في `f = g + h`).
   - **فحص النسخة القديمة (Stale Check)**: `if (current.g > bestG[boardKey(current.board)]) continue;`
   - **هنا يتم عدّ الحالة:** `exploredStates++;`
   - **فحص الهدف:** `if (current.h == 0)` ← يطبع الحل ويخرج من `aStar()`.
   - إذا لم تكن الهدف: يبحث عن `0`، يجرّب الحركات الـ 4 (`Up, Down, Left, Right`)، ويضيف الحالات الجديدة أو الأفضل تكلفة إلى `open`.
6. **إيقاف المؤقت** وحساب الزمن بالملي ثانية `duration.count()`.

### لماذا يعطي `exploredStates = 1` حتى لو كانت اللوحة محلولة أصلاً؟
- **بالعربي:** لأن دالة `isSolvable()` تفحص **فقط** هل اللوحة قابلة للحل (زوجية الانعكاسات)، ولا تفحص هل هي الهدف أم لا. لذلك عند دخول `aStar()`، يتم إدخال حالة البداية في الطابور `open`، ثم في أول دورة للحلقة يتم سحبها وفحص أنها ليست قديمة (`stale`)، وبعدها مباشرة يتم تنفيذ `exploredStates++` (فتصبح `1`) **قبل** سطر فحص الهدف `if (current.h == 0)`. وبما أن `h == 0`، ينتهي البحث فوراً بـ `0 moves` و `1 explored state`.
- **English (to memorize):**
  > "`isSolvable()` only checks inversion parity, not whether the board is already the goal. Inside `aStar()`, the initial state is pushed into the priority queue, popped on the first iteration, counted by `exploredStates++`, and then tested with `current.h == 0`, which succeeds immediately with 0 moves."

---

## 2. تفنيد المصطلحات الأساسية (Core Concepts & Code Terms)

### 1) State-Space Search (البحث في فضاء الحالات)
- **English (to memorize):**
  > "State-space search models a problem as a set of states (board configurations) and actions (tile slides), searching for a path from the initial state to the goal state."
- **الشرح بالعربي:** كل ترتيب ممكن للأرقام في اللوحة يُسمّى **حالة (State)**، وكل حركة قانونية تنقلنا من حالة إلى حالة أخرى عبر حافة (Transition). حل اللغز يعني إيجاد أقصر مسار من حالة البداية إلى حالة الهدف داخل هذا الفضاء. (في 3×3 يوجد $9! = 362,880$ حالة إجمالية، نصفها فقط $181,440$ قابل للوصول إلى الهدف).

### 2) A* Search & `f(n) = g(n) + h(n)`
- **English (to memorize):**
  > "A* is an informed best-first search algorithm that evaluates each node using `f(n) = g(n) + h(n)`, where `g(n)` is the actual cost from the start and `h(n)` is the heuristic estimate to the goal."
- **الشرح بالعربي:**
  - `g(n)`: عدد الحركات الفعلية التي قطعناها من البداية حتى العقدة `n`.
  - `h(n)`: تقدير تقريبي (Heuristic) لعدد الحركات المتبقية من `n` إلى الهدف.
  - `f(n)`: التكلفة الكلية المقدّرة للمسار عبر `n`.
  - لأننا نختار دائماً أقل `f(n)` و`h(n)` لا تبالغ في التقدير (**Admissible**)، تضمن `A*` الوصول إلى **أقصر مسار ممكن**.

### 3) Manhattan Distance Heuristic & Goal Coordinate Formulas
- **المعادلات:**
  ```text
  goalRow = (t - 1) / 3
  goalCol = (t - 1) % 3
  h(n) = Σ (|row - goalRow| + |col - goalCol|)
  ```
- **English (to memorize):**
  > "Manhattan Distance sums the horizontal and vertical grid steps each numbered tile (1–8) needs to reach its goal cell. We subtract 1 from tile `t` because goal positions are 0-indexed (0–2). The empty slot `0` is excluded because the heuristic only measures distances of numbered tiles."
- **الشرح بالعربي:**
  - **لماذا `(t - 1) / 3` و `(t - 1) % 3`؟**
    لأن هدفنا هو:
    - صف 0: `1 2 3`
    - صف 1: `4 5 6`
    - صف 2: `7 8 0`
    مصفوفات C++ تبدأ من `0`، فإذا طرحنا `1` من الرقم `t` يصبح: الرقم `1` فهرسه `0`، والرقم `5` فهرسه `4`. بقسمة `4 / 3` نحصل على الصف `1`، وباقي القسمة `4 % 3` نحصل على العمود `1` ← إذن مكان `5` في الهدف هو `(1, 1)`!
  - **لماذا القيمة المطلقة `|...|`؟** لأننا نريد المسافة الموجبة بغض النظر عن الاتجاه (أعلى/أسفل أو يمين/يسار).
  - **لماذا نستثني `0`؟** لأن `0` يمثل الفراغ وليس قطعة مرقمة لها هدف محسوب؛ ولو حسبناه مع القطع لعدّينا الحركة مرتين وقد يبالغ `h(n)` في التقدير فينكسر ضمان المثالية (Admissibility).

### 4) The `Node` Struct (الغرض من العقدة)
- **English (to memorize):**
  > "A `Node` represents a search state in A*, storing its `3×3` board, path cost `g`, heuristic `h`, and the `moves` vector recording how we reached it."
- **الشرح بالعربي:** الطابور لا يكفي أن يخزن اللوحة وحدها؛ نحتاج معرفة كم حركة استغرقنا (`g`)، كم تبقى تقريباً (`h`)، وما هي سلسلة الاتجاهات (`moves`) التي أوصلتنا لهذه اللوحة حتى نطبعها عندما نصل للهدف.

### 5) `priority_queue` & `LowerPriority`
- **English (to memorize):**
  > "The priority queue acts as a min-heap ordered by `LowerPriority`, always returning the node with the smallest `f = g + h` (and smallest `h` on ties)."
- **الشرح بالعربي:** في C++ الـ `priority_queue` الافتراضي يخرج **أكبر** عنصر (Max-Heap). لذلك كتبنا `LowerPriority` باستخدام علامة `>` ليُخرج **أصغر** `f = g + h` (Min-Heap). وإذا تساوى `f` لعقدتين (`scoreA == scoreB`) يفضّل العقدة ذات `h` الأصغر لأنها أقرب للهدف.

### 6) `map<string, int> bestG` & Stale Entries (المدخلات القديمة)
- **English (to memorize):**
  > "`bestG` maps each serialized board state to the lowest `g`-cost found so far, preventing cycles and letting us skip stale (worse-cost) entries from the priority queue."
- **الشرح بالعربي:** قد نصل لنفس شكل اللوحة بطريقين: الأول بـ 6 حركات ثم نكتشف طريقاً أفضل بـ 4 حركات. `bestG` يحفظ أقل `g` وصلنا بها لكل لوحة. وإذا سحبنا لاحقاً النسخة القديمة ذات التكلفة 6 من الطابور نجد `current.g > bestG[key]` فنتجاهلها بـ `continue` دون استكشافها.

### 7) `boardKey()`
- **English (to memorize):**
  > "`boardKey()` converts the `3×3` integer array into a 9-character string so `std::map` can store, compare, and look up board states easily."
- **الشرح بالعربي:** المصفوفة `int board[3][3]` لا تصلح مباشرة كمفتاح داخل `std::map`، لذا تحولها `boardKey()` إلى نص من 9 خانات مثل `"123406758"` لتسهيل التخزين والمقارنة السريعة.

### 8) Tile vs. Cell (هل Tile تعني Cell؟)
- **English (to memorize):**
  > "A **cell** is a fixed `(row, col)` position on the `3×3` grid, whereas a **tile** is a numbered piece (`1–8`) that slides between cells; `0` denotes the empty cell."
- **الشرح بالعربي:**
  - **Cell (خلية/خانة):** الموقع الثابت في الشبكة مثل الصف 0 العمود 1.
  - **Tile (قطعة/بلاطة):** الرقم الذي يتحرك من خلية إلى أخرى (`1` إلى `8`)، أما `0` فهو الخلية الفارغة.

---

## 3. مفاهيم مهمة من الكتاب المرجعي (Russell & Norvig, 4th ed.)

### أ) Uninformed Search vs. Informed Search
- **English (to memorize):**
  > "Uninformed (blind) search explores states without knowing how close they are to the goal (e.g., BFS, DFS). Informed search uses a heuristic `h(n)` to estimate goal distance and guide exploration (e.g., A*). Our project uses **Informed Search**."
- **الشرح بالعربي:**
  - **البحث غير الموجّه / الأعمى (Uninformed / Blind Search):** مثل BFS وDFS، يبحث دون أي مؤشر عن قربه من الهدف، فيفحص عدداً ضخماً من الحالات.
  - **البحث الموجّه (Informed / Heuristic Search):** مثل A*، يستخدم دالة تقدير (`h(n)`) لتوجيه البحث نحو الهدف وتقليل الحالات المستكشفة. مشروعنا يعتمد **Informed Search**.

### ب) مقارنة هيورستيك $h_1$ (Misplaced Tiles) مع $h_2$ (Manhattan Distance)
- **English (to memorize):**
  > "Russell & Norvig compare two admissible heuristics for the 8-puzzle: `h1` (number of misplaced tiles) and `h2` (Manhattan Distance). Since `h1(n) ≤ h2(n) ≤ h*(n)` for every state, `h2` **dominates** `h1`—meaning A* with Manhattan Distance expands significantly fewer nodes while still guaranteeing the optimal solution."
- **الشرح بالعربي (نقطة قوية جداً للمناقشة):**
  في كتاب *Russell & Norvig* (الفصل الخاص بالبحث الموجّه)، يذكر المؤلفان دالتين للـ 8-Puzzle:
  1. **$h_1$ (Misplaced Tiles):** تحسب فقط عدد القطع الموجودة في غير مكانها الصحيح (مثلاً إذا كانت القطعة بعيدة 4 خطوات أو خطوة واحدة تعدّها 1 فقط).
  2. **$h_2$ (Manhattan Distance):** تحسب مجموع المسافات الأفقية والعمودية لكل قطعة عن مكانها الصحيح.
  - **لماذا $h_2$ أفضل؟**
    لأن $h_2(n) \ge h_1(n)$ دائماً (أي أن $h_2$ **تهيمن / Dominates** على $h_1$) وفي نفس الوقت تبقى مقبولة (Admissible أي $\le$ التكلفة الحقيقية $h^*(n)$). ويثبت الكتاب بالتجارب الجدولية أن `A*` باستخدام **Manhattan Distance ($h_2$)** توسّع عدداً أقل بكثير من العقد (وتقلل معامل التفرع الفعّال Effective Branching Factor) مقارنةً بـ $h_1$ أو بالبحث الأعمى، مع الحفاظ على نفس الحل الأمثل.

### ج) مسائل الذكاء الاصطناعي الكلاسيكية الأخرى في الكتاب (Tic-Tac-Toe, 8-Queens, Sudoku)
قد يسألك الدكتور: *"أين يقع 8-Puzzle مقارنة بمسائل أخرى في الكتاب مثل Tic-Tac-Toe أو 8-Queens أو Sudoku؟"*
- **English (to memorize):**
  - **8-Puzzle:** Single-agent, deterministic **pathfinding** problem — the sequence of moves matters (solved with A*).
  - **8-Queens & Sudoku:** **Constraint Satisfaction / Configuration** problems — only the final valid state matters, not the path to reach it.
  - **Tic-Tac-Toe:** **Adversarial (two-player) game** — requires algorithms like Minimax because an opponent actively tries to win.
- **الشرح بالعربي:**
  1. **8-Puzzle (مشروعنا):** مسألة **لاعب واحد (Single-Agent)** حتمية، والهدف فيها **أقصر مسار** من البداية للهدف (تُحل بخوارزميات البحث مثل A*).
  2. **8-Queens & Sudoku:** مسائل **تحقيق قيود (CSP / Configuration)** — لا يهمنا ترتيب الخطوات التي وصلنا بها للحل، بل يهمنا فقط **الحالة النهائية** التي تحقق الشروط (لا تهديد بين الملكات، ولا تكرار في صفوف/أعمدة/مربعات السودوكو).
  3. **Tic-Tac-Toe (X-O):** مسألة **بحث تنافسي (Adversarial Search)** بين لاعبين، وهنا لا نستخدم A* لأن هناك خصماً يحاول إفشالك، بل نستخدم خوارزميات مثل **Minimax** و **Alpha-Beta Pruning**.

---

## 4. أسئلة متوقعة سريعة من الدكتور وإجاباتها النموذجية (Quick Q&A)

1. **Why is Manhattan Distance admissible?**
   > Each move shifts only one numbered tile by 1 step horizontally or vertically, so the true remaining moves can never be less than the sum of individual grid distances.
2. **What happens if `h(n)` overestimates the cost?**
   > A* may lose optimality and return a suboptimal path, even though it might run faster.
3. **Why check `isSolvable()` before `aStar()`?**
   > Half of all `9!` states are unreachable from the goal due to odd inversion parity. Checking inversions in `O(1)` (fixed 8 elements) avoids exploring all reachable unsolvable states.
4. **Why do you use `map<string, int> bestG` instead of just `set<string> visited`?**
   > Storing `bestG` allows updating a state if a shorter path (`next.g < bestG[key]`) is discovered later, and lets us skip stale queue entries cleanly.
5. **Can your program accept user input at runtime?**
   > In the current version, the initial board is configured directly inside `main()`; runtime user input is planned as future work.
