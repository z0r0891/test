# Push_swap: دليل التصميم والـ Architecture

هذا الدليل يشرح كيف سيكون المشروع، وما هي الـ Prototypes، ولماذا نستعمل كل عنصر. لا يحتوي على Implementation كاملة: كتابتها مهمتك أنت وزميلك.

## الفهرس

1. المطلوب في المشروع
2. Doubly Linked List
3. تصميم الـ Structures
4. Stack Management
5. العمليات الإحدى عشرة
6. Parsing و Validation
7. Indexing
8. Disorder Metric
9. Sorting Utilities
10. الخوارزمية البسيطة: Bubble Sort
11. الخوارزمية المتوسطة: Chunk Sort
12. الخوارزمية المعقدة: Radix Sort LSD
13. Adaptive Strategy
14. Benchmark Mode
15. Bonus: checker
16. تنظيم الملفات
17. Roadmap
18. أسئلة للدفاع

---

## 1. المطلوب في المشروع

عندنا Stack A فيه أرقام بدون تكرار، و Stack B فارغ. الهدف ترتيب A تصاعدياً (الأصغر في الأعلى) وطباعة العمليات المستعملة.

| المطلوب | التفاصيل |
|---|---|
| عدد المتعلمين | 2، ويجب أن يفهم كل واحد كل الكود |
| الاستراتيجيات | `--simple` و `--medium` و `--complex` و `--adaptive` |
| الافتراضي | `--adaptive` |
| `--bench` | معلومات تُطبع في `stderr` |
| الأخطاء | `Error\n` في `stderr` |
| بدون Arguments | لا يُطبع أي شيء |
| الدوال المسموحة | `read`, `write`, `malloc`, `free`, `exit`, و `ft_printf` الخاصة بك، و libft |
| ممنوع | Global variables |

أهداف الأداء:

| العدد | Pass | Good | Excellent |
|---|---|---|---|
| 100 | أقل من 2000 | أقل من 1500 | أقل من 700 |
| 500 | أقل من 12000 | أقل من 8000 | أقل من 5500 |

قواعد Norminette المؤثرة على التصميم:

- 25 سطراً كحد أقصى لكل Function.
- 5 Functions كحد أقصى في كل ملف `.c`.
- 4 Parameters و 5 متغيرات محلية كحد أقصى.
- ممنوع `for` و `switch` و `do while` و ternary. نستعمل `while` و `if`.

---

## 2. Doubly Linked List

### ما هي؟

مجموعة Nodes، كل Node تعرف عنوان التي قبلها وعنوان التي بعدها.

```text
          top                                         bottom
           |                                            |
           v                                            v
NULL <-- [55] <--> [66] <--> [33] <--> [12] <--> [78] <--> [95] --> NULL
```

### لماذا نستعملها؟

| البنية | `ra` | `rra` | `pa` / `pb` |
|---|---|---|---|
| Array | إزاحة كل العناصر | إزاحة كل العناصر | إزاحة كل العناصر |
| Singly Linked List مع `bottom` | سريعة | بحث عن ما قبل الأخيرة | سريعة |
| Doubly Linked List | سريعة | سريعة | سريعة |

في الـ Doubly Linked List نجد الـ Node التي قبل الأخيرة مباشرة عبر `bottom->prev`.

ملاحظة مهمة: الـ Complexity في الـ subject تُحسب بعدد العمليات المطبوعة. بنية البيانات تؤثر على سرعة البرنامج ووضوحه، لا على عدد العمليات.

### قواعد يجب أن تبقى صحيحة دائماً

1. `top->prev == NULL`
2. `bottom->next == NULL`
3. لكل Node لها `next`: `node->next->prev == node`
4. إذا كان `size == 0` فإن `top == NULL` و `bottom == NULL`
5. إذا كان `size == 1` فإن `top == bottom`

---

## 3. تصميم الـ Structures

```c
typedef struct s_node
{
    int             value;
    int             index;
    struct s_node   *prev;
    struct s_node   *next;
}   t_node;

typedef struct s_stack
{
    t_node  *top;
    t_node  *bottom;
    int     size;
}   t_stack;

typedef enum e_op
{
    OP_SA,
    OP_SB,
    OP_SS,
    OP_PA,
    OP_PB,
    OP_RA,
    OP_RB,
    OP_RR,
    OP_RRA,
    OP_RRB,
    OP_RRR,
    OP_COUNT
}   t_op;

typedef enum e_strategy
{
    STRAT_NONE,
    STRAT_SIMPLE,
    STRAT_MEDIUM,
    STRAT_COMPLEX,
    STRAT_ADAPTIVE
}   t_strategy;

typedef struct s_ctx
{
    t_stack     a;
    t_stack     b;
    t_strategy  selected;
    t_strategy  executed;
    int         bench;
    long        mistakes;
    long        pairs;
    int         counts[OP_COUNT];
    int         total;
}   t_ctx;
```

### لماذا كل Field؟

| Field | لماذا نحتاجه |
|---|---|
| `value` | الرقم الأصلي، لا يتغير أبداً |
| `index` | رتبة الرقم من 0 إلى N-1، تستعمله الخوارزميات |
| `prev` | للرجوع نحو الأعلى، ضروري في `rra` |
| `next` | للنزول نحو الأسفل |
| `top` | العمليات تبدأ من الأعلى |
| `bottom` | `ra` و `rra` تحتاجان الأسفل مباشرة |
| `size` | معرفة العدد دون Traversal |
| `selected` | الاستراتيجية التي طلبها المستخدم |
| `executed` | الخوارزمية التي نُفذت فعلاً، مهمة في Adaptive |
| `bench` | هل نطبع الإحصائيات |
| `mistakes` و `pairs` | لحساب Disorder بدون `float` |
| `counts` و `total` | عدد كل عملية والمجموع |

### لماذا `t_ctx`؟

الـ Global variables ممنوعة. نجمع حالة البرنامج في Structure واحدة ونمرر عنوانها. هكذا تبقى الـ Prototypes قصيرة ولا نتجاوز 4 Parameters.

### كيف سيكون الـ Stack في الـ Memory؟

```text
ctx
 |
 +-- a : top ----> [55] <--> [66] <--> [33] <--> [12] <---- bottom      size = 4
 |
 +-- b : top = NULL                                   bottom = NULL    size = 0
```

`t_ctx` يمكن أن يكون متغيراً محلياً في `main`. الـ Nodes فقط تُنشأ بـ `malloc`.

---

## 4. Stack Management

```c
void    stack_init(t_stack *stack);
t_node  *node_new(int value);
void    stack_push_top(t_stack *stack, t_node *node);
void    stack_push_bottom(t_stack *stack, t_node *node);
t_node  *stack_pop_top(t_stack *stack);
t_node  *stack_pop_bottom(t_stack *stack);
void    stack_clear(t_stack *stack);
```

| Function | المسؤولية | Return | تعدل الـ Stack؟ | لماذا |
|---|---|---|---|---|
| `stack_init` | `top = NULL`, `bottom = NULL`, `size = 0` | `void` | نعم | تفادي قيم عشوائية |
| `node_new` | `malloc` وتهيئة Node، `index = -1` | Node أو `NULL` | لا | مكان واحد لإنشاء Nodes |
| `stack_push_top` | ربط Node في الأعلى | `void` | نعم | أساس `pa`, `pb`, `sa`, `rra` |
| `stack_push_bottom` | ربط Node في الأسفل | `void` | نعم | أساس `ra` والـ Parsing |
| `stack_pop_top` | فصل الأولى دون `free` | Node أو `NULL` | نعم | أساس `pa`, `pb`, `sa`, `ra` |
| `stack_pop_bottom` | فصل الأخيرة دون `free` | Node أو `NULL` | نعم | أساس `rra` |
| `stack_clear` | `free` لكل Nodes | `void` | نعم | منع Memory Leaks |

مثال استعمال:

```c
t_node  *node;

node = stack_pop_top(&ctx->a);
if (node)
    stack_push_top(&ctx->b, node);
```

### خطوات `stack_pop_top`

```text
Before:    top -> [55] <--> [66] <--> [33]
Step 1:    node = top
Step 2:    top = top->next
Step 3:    if top exists:  top->prev = NULL
           else:           bottom = NULL
Step 4:    node->next = NULL
Step 5:    size = size - 1
After:     top -> [66] <--> [33]          node -> [55]
```

### خطوات `stack_push_bottom`

```text
Before:    [66] <--> [33] <- bottom       node -> [55]
Step 1:    node->prev = bottom
Step 2:    node->next = NULL
Step 3:    if bottom exists:  bottom->next = node
           else:              top = node
Step 4:    bottom = node
Step 5:    size = size + 1
After:     [66] <--> [33] <--> [55] <- bottom
```

اكتب خطوات `stack_push_top` و `stack_pop_bottom` بنفسك: هي الصورة المعكوسة.

---

## 5. العمليات الإحدى عشرة

### التصميم

نفصل بين **تنفيذ** العملية و **طباعتها**:

```c
void    stack_swap(t_stack *stack);
void    stack_push(t_stack *src, t_stack *dst);
void    stack_rotate(t_stack *stack);
void    stack_reverse_rotate(t_stack *stack);

void    op_apply(t_stack *a, t_stack *b, t_op op);
void    op_print(t_op op);
void    op_exec(t_ctx *ctx, t_op op);
```

| Function | المسؤولية |
|---|---|
| الأربع الأولى | تغيير الروابط فقط |
| `op_apply` | اختيار الحركة حسب `t_op` |
| `op_print` | كتابة اسم العملية متبوعاً بـ `\n` في `stdout` |
| `op_exec` | `op_apply` ثم `op_print` ثم تحديث `counts` و `total` |

لماذا هذا الفصل؟ `push_swap` يستعمل `op_exec`، و `checker` يستعمل `op_apply` فقط. نفس الكود يخدم البرنامجين.

```c
op_exec(ctx, OP_PB);
op_exec(ctx, OP_RRA);
```

بما أن `switch` ممنوع، قسّم `op_apply` إلى Functions صغيرة `static` تستعمل `if`.

### الجدول الكامل

| العملية | التنفيذ |
|---|---|
| `sa` | `stack_swap(a)` |
| `sb` | `stack_swap(b)` |
| `ss` | الاثنتان معاً |
| `pa` | `stack_push(b, a)` |
| `pb` | `stack_push(a, b)` |
| `ra` | `stack_rotate(a)` |
| `rb` | `stack_rotate(b)` |
| `rr` | الاثنتان معاً |
| `rra` | `stack_reverse_rotate(a)` |
| `rrb` | `stack_reverse_rotate(b)` |
| `rrr` | الاثنتان معاً |

`ss` و `rr` و `rrr` تُحسب وتُطبع كعملية **واحدة**.

### Swap

```text
Before:   [55] <--> [66] <--> [33]
          first  = pop_top      -> 55
          second = pop_top      -> 66
          push_top(first)
          push_top(second)
After:    [66] <--> [55] <--> [33]
```

إذا كان `size < 2` لا نفعل شيئاً.

### Push

```text
Before:   A: [55] <--> [66]        B: [33]
pb:       node = pop_top(A)
          push_top(B, node)
After:    A: [66]                  B: [55] <--> [33]
```

إذا كان المصدر فارغاً لا نفعل شيئاً.

### Rotate

```text
Before:   [55] <--> [66] <--> [33]
          node = pop_top
          push_bottom(node)
After:    [66] <--> [33] <--> [55]
```

### Reverse Rotate

```text
Before:   [55] <--> [66] <--> [33]
          node = pop_bottom
          push_top(node)
After:    [33] <--> [55] <--> [66]
```

### الحالات الخاصة

| الحالة | swap | push من المصدر | rotate / reverse |
|---|---|---|---|
| فارغ | لا شيء | لا شيء | لا شيء |
| Node واحدة | لا شيء | المصدر يصبح فارغاً | لا شيء |
| Nodeان | تبديل | تبقى واحدة | تبديل الترتيب |
| أكثر | الأولى والثانية فقط | تنتقل الأولى | يدور الكل |

لاحظ: لا نبدل `value` أبداً. الـ Nodes نفسها هي التي تتحرك.

---

## 6. Parsing و Validation

```c
int     parse_args(t_ctx *ctx, int argc, char **argv);
int     parse_flag(t_ctx *ctx, const char *arg);
int     parse_token(t_ctx *ctx, const char **cursor);
int     parse_int(const char **cursor, int *out);
int     has_value(const t_stack *stack, int value);
void    exit_error(t_ctx *ctx);
```

| Function | المسؤولية | Return | تعدل A؟ |
|---|---|---|---|
| `parse_args` | المرور على `argv` | 1 نجاح، 0 خطأ | نعم |
| `parse_flag` | قراءة `--simple` و `--bench` وغيرها | 1 أو 0 | لا |
| `parse_token` | قراءة رقم وإضافته في أسفل A | 1 أو 0 | نعم |
| `parse_int` | تحويل النص مع فحص Overflow | 1 أو 0 | لا |
| `has_value` | البحث عن Duplicate | 1 أو 0 | لا |
| `exit_error` | تحرير الذاكرة، كتابة `Error`، الخروج | `void` | يحررها |

لماذا لا نستعمل `atoi`؟ لأنها لا تخبرنا بالخطأ ولا بالـ Overflow. لذلك `parse_int` ترجع نجاحاً أو فشلاً، والرقم يخرج عبر `out`. اقرأ في متغير `long` وتوقف فور تجاوز حدود `int`.

لماذا `push_bottom`؟ لأن أول Argument يجب أن يبقى في الأعلى.

| Input | النتيجة |
|---|---|
| `./push_swap` | لا شيء |
| `./push_swap 1 2 3` | لا شيء، مرتب |
| `./push_swap "3 1 2"` | مقبول (اختيار ننصح به) |
| `./push_swap 1 one` | Error |
| `./push_swap 3 2 3` | Error |
| `./push_swap 2147483648` | Error |
| `./push_swap ""` | Error |
| `./push_swap +` أو `-` | Error |

قرارات تتفقان عليها: ماذا يحدث عند إعطاء selectorين معاً؟ ننصح بـ `Error`.

---

## 7. Indexing

### لماذا؟

| المفهوم | معناه | هل يتغير؟ |
|---|---|---|
| `value` | الرقم الأصلي | لا |
| `index` | رتبته بين كل الأرقام | لا |
| `position` | مكانه الحالي من `top` | نعم مع كل حركة |

```text
Value:     55   66   33   12   78   95
Index:      2    3    1    0    4    5
Position:   0    1    2    3    4    5

After ra:
Value:     66   33   12   78   95   55
Index:      3    1    0    4    5    2
Position:   0    1    2    3    4    5
```

الفوائد:

- القيم قد تكون سالبة أو متباعدة جداً، أما Indexes فهي دائماً من 0 إلى N-1.
- حدود الـ Chunks تصبح حساباً بسيطاً.
- Radix لا يحتاج إلى معالجة الأرقام السالبة، وعدد الـ Bits يكون صغيراً.

### كيف؟

الـ Index يساوي **عدد العناصر الأصغر**. الرقم 55 أصغر منه 33 و 12، إذن `index = 2`.

```c
void    assign_indexes(t_stack *stack);
int     count_smaller(const t_stack *stack, int value);
```

```text
for each node in A:
    node.index = count_smaller(A, node.value)
```

نحتاج إلى Traversal داخل Traversal: وقت O(n²) في الـ CPU، لكنه لا يولد أي عملية Push_swap. نغير `index` فقط، ولا نغير ترتيب الـ Nodes لأنه هو المشكلة التي سنحلها.

---

## 8. Disorder Metric

هو نسبة الأزواج الموجودة في ترتيب خاطئ. يُحسب **قبل أي حركة**.

```c
void    compute_disorder(t_ctx *ctx);
```

```text
Stack:  55 66 33 12 78 95
Wrong pairs: (55,33) (55,12) (66,33) (66,12) (33,12)
mistakes = 5
pairs    = 15
disorder = 33.33 %
```

لماذا نخزن `mistakes` و `pairs` بدل `double`؟

```text
disorder < 0.2     <=>   mistakes * 5 < pairs
disorder < 0.5     <=>   mistakes * 2 < pairs
percent * 100       =    (mistakes * 10000 + pairs / 2) / pairs
```

هكذا نطبع رقمين بعد الفاصلة بأعداد صحيحة. إذا كان `size < 2` فإن `pairs = 0`: لا تقسم على صفر.

---

## 9. Sorting Utilities

```c
int     stack_is_sorted(const t_stack *stack);
int     find_position(const t_stack *stack, int index);
t_node  *find_max(const t_stack *stack);
int     count_bits(int max_index);
int     int_sqrt(int number);
void    bring_to_top_a(t_ctx *ctx, int position);
void    bring_to_top_b(t_ctx *ctx, int position);
```

| Function | المسؤولية | Return | تعدل Stack؟ |
|---|---|---|---|
| `stack_is_sorted` | هل القيم تصاعدية | 1 أو 0 | لا |
| `find_position` | مكان Index معين | Position أو -1 | لا |
| `find_max` | أكبر Index | Node أو `NULL` | لا |
| `count_bits` | عدد Bits لأكبر Index | `int` | لا |
| `int_sqrt` | جذر تقريبي لتحديد الـ Chunks | `int` | لا |
| `bring_to_top_a/b` | إيصال Position إلى الأعلى بأقصر طريق | `void` | نعم |

قاعدة أقصر طريق:

```text
if position <= size / 2:
    rotate, position times
else:
    reverse rotate, (size - position) times
```

---

## 10. الخوارزمية البسيطة: Bubble Sort, O(n²)

```c
void    sort_simple(t_ctx *ctx);
```

### الفكرة

نقارن أول Nodeين، نستعمل `sa` إذا كانتا بترتيب خاطئ، ثم `ra`. في كل Pass يصل أكبر عنصر متبقٍّ إلى مكانه.

```text
repeat while A is not sorted (pass = 0, 1, 2, ...):
    repeat (size - 1 - pass) times:
        if top.index > top.next.index:
            sa
        ra
    rotate A until it is back to its starting orientation
```

انتبه: الـ Stack دائري أثناء `ra`، لذلك لا تقارن آخر عنصر بأول عنصر، ولا تقارن الجزء الذي رُتب. للرجوع اختر الأقصر بين `ra` و `rra`.

### مثال

```text
A = 3 1 2
compare 3,1 -> sa   A = 1 3 2
ra                  A = 3 2 1
compare 3,2 -> sa   A = 2 3 1
ra                  A = 3 1 2
ra                  A = 1 2 3
```

### الحدود

عدد العمليات ينمو مثل n². مع 100 عنصر عشوائي يتجاوز بكثير 2000 عملية. هذا مقبول لأن أهداف الأداء لا يمكن بلوغها بخوارزمية O(n²) من هذا النوع، لكن يجب ألا يختارها Adaptive لقائمة ذات Disorder مرتفع.

### حالات صغيرة (تحسين مهم)

```c
void    sort_two(t_ctx *ctx);
void    sort_three(t_ctx *ctx);
void    sort_small(t_ctx *ctx);
```

ترتيب 3 عناصر يحتاج عمليتين على الأكثر.

---

## 11. الخوارزمية المتوسطة: Chunk Sort, O(n√n)

```c
void    sort_medium(t_ctx *ctx);
void    push_chunks_to_b(t_ctx *ctx, int chunk_size);
void    push_back_to_a(t_ctx *ctx);
```

### الفكرة

نقسم Indexes إلى مجموعات حجم كل واحدة تقريباً √n.

```text
chunk k contains:   k * chunk_size  <=  index  <  (k + 1) * chunk_size
```

### مثال كامل (chunk_size = 3)

```text
A = 2 3 1 0 4 5

Chunk 0 (index 0..2):
    pb          A = 3 1 0 4 5      B = 2
    ra          A = 1 0 4 5 3      B = 2
    pb pb       A = 4 5 3          B = 0 1 2

Chunk 1 (index 3..5):
    pb pb pb    A = empty          B = 3 5 4 0 1 2

Return (always the maximum of B):
    rb pa       A = 5
    pa          A = 4 5
    rrb pa      A = 3 4 5
    rrb pa      A = 2 3 4 5
    rb pa       A = 1 2 3 4 5
    pa          A = 0 1 2 3 4 5
```

### لماذا O(n√n)؟

| المرحلة | التكلفة |
|---|---|
| دفع الـ Chunks | حوالي √n مرة دوران على n عنصر |
| إرجاع العناصر | لكل عنصر بحث داخل مجال بحجم √n تقريباً |
| المجموع | O(n√n) |

### تقليل الـ Rotations

- ابحث عن أقرب عنصر من الـ Chunk من الأعلى ومن الأسفل واختر الأقصر.
- بعد `pb`، إذا كان العنصر من النصف الأدنى للـ Chunk استعمل `rb` ليذهب إلى أسفل B.
- إذا احتجت `ra` و `rb` معاً استعمل `rr`.
- جرّب أحجاماً مختلفة للـ Chunk مع بقائها متناسبة مع √n، وقس النتائج.

---

## 12. الخوارزمية المعقدة: Radix Sort LSD, O(n log n)

```c
void    sort_complex(t_ctx *ctx);
void    radix_pass(t_ctx *ctx, int bit);
```

### LSD أم MSD؟

- LSD يبدأ من Bit الأقل أهمية. كل Pass يمر على كل العناصر ثم يجمعها. بسيط جداً مع Stackين.
- MSD يبدأ من Bit الأكثر أهمية ويحتاج إلى تتبع مجموعات فرعية، وهو أصعب هنا.

### اختبار Bit

```text
(index >> bit) & 1
```

### الخوارزمية

```text
for each bit from 0 to count_bits(size - 1) - 1:
    repeat size times:
        if current bit of top.index is 1:
            ra
        else:
            pb
    while B is not empty:
        pa
```

### مثال

```text
A (index) = 2 3 1 0        binary: 10 11 01 00

bit 0:  pb ra ra pb pa pa      A = 2 0 3 1
bit 1:  ra pb ra pb pa pa      A = 0 1 2 3
```

### لماذا تعمل؟

كل Pass يحافظ على الترتيب النسبي للعناصر التي لها نفس الـ Bit (Stable). لذلك لا يضيع عمل الـ Passes السابقة.

### عدد العمليات بهذا الشكل

| n | Bits | العمليات | المستوى |
|---|---|---|---|
| 100 | 7 | 1084 | Good |
| 500 | 9 | 6784 | Good |

للوصول إلى Excellent تحتاج إلى تحسينات أو خوارزمية O(n log n) أخرى مثل Quick Sort بتقسيم الـ Stacks.

---

## 13. Adaptive Strategy

```c
void    sort_adaptive(t_ctx *ctx);
void    run_strategy(t_ctx *ctx);
```

| Disorder | الخوارزمية | Complexity |
|---|---|---|
| أقل من 0.2 | Simple | O(n²) |
| من 0.2 إلى أقل من 0.5 | Medium | O(n√n) |
| 0.5 فأكثر | Complex | O(n log n) |

ملاحظة مهمة: القوائم العشوائية يكون Disorder فيها قريباً من 0.5، فقد تذهب إلى Medium أو Complex. إذن **يجب أن تحقق الخوارزميتان معاً أهداف الأداء**.

في الـ README يجب شرح: سبب الحدود، التقنية في كل مجال، و Complexity للوقت وللمساحة. المساحة: O(n) للـ Nodes، و O(1) إضافية تقريباً لأننا ننقل نفس الـ Nodes.

فكّرا أيضاً: Bubble Sort على قائمة شبه مرتبة ما زال يدور على كل العناصر. قارنوه بطريقة تدفع العناصر الخارجة عن مكانها إلى B ثم تعيدها، مع الحفاظ على O(n²).

---

## 14. Benchmark Mode

```c
void    bench_print(const t_ctx *ctx);
void    bench_print_disorder(const t_ctx *ctx);
void    bench_print_strategy(const t_ctx *ctx);
void    bench_print_counts(const t_ctx *ctx);
```

يُطبع بعد الترتيب، في `stderr` (fd 2)، وفقط مع `--bench`:

- Disorder بنسبة مئوية ورقمين بعد الفاصلة.
- اسم الاستراتيجية و Complexity.
- المجموع الكلي.
- عدد كل عملية من الإحدى عشرة.

يجب أن تكتب `ft_printf` الخاصة بك أو دوال كتابة تقبل fd.

---

## 15. Bonus: checker

لا يُقيّم إلا إذا كان الـ Mandatory كاملاً بدون أخطاء.

```c
int     read_line_bonus(char *buffer, int capacity);
int     parse_op_bonus(const char *line, t_op *op);
int     run_instructions_bonus(t_ctx *ctx);
```

```text
parse arguments
read instructions from stdin until end of file
    unknown or badly formatted instruction -> Error
    otherwise op_apply
if A is sorted and B is empty -> OK
else -> KO
```

---

## 16. تنظيم الملفات

```text
push_swap/
├── Makefile
├── README.md
├── libft/
├── include/
│   ├── push_swap.h
│   └── checker_bonus.h
├── src/
│   ├── main.c
│   ├── parsing/
│   │   ├── parse_args.c
│   │   ├── parse_int.c
│   │   └── error.c
│   ├── stack/
│   │   ├── stack_init.c
│   │   ├── stack_push.c
│   │   ├── stack_pop.c
│   │   └── stack_index.c
│   ├── operations/
│   │   ├── moves.c
│   │   ├── op_apply.c
│   │   └── op_exec.c
│   ├── metrics/
│   │   ├── disorder.c
│   │   ├── bench.c
│   │   └── bench_counts.c
│   ├── sorting/
│   │   ├── strategy.c
│   │   ├── simple_sort.c
│   │   ├── small_sort.c
│   │   ├── medium_sort.c
│   │   └── complex_sort.c
│   └── utils/
│       ├── search.c
│       ├── rotate_to.c
│       └── math.c
└── bonus/
    ├── checker_bonus.c
    └── instructions_bonus.c
```

| المجلد | المسؤولية |
|---|---|
| `include` | Structures و Prototypes |
| `parsing` | قراءة المدخلات والتحقق منها |
| `stack` | التعامل مع الـ Nodes |
| `operations` | العمليات الإحدى عشرة |
| `metrics` | Disorder و Benchmark |
| `sorting` | الاستراتيجيات الأربع |
| `utils` | أدوات مشتركة |
| `bonus` | checker |

### مسار البرنامج

```text
main
 |-- init ctx
 |-- parse_args          -> error: exit_error
 |-- assign_indexes
 |-- compute_disorder
 |-- run_strategy        -> only if A is not sorted
 |-- bench_print         -> only with --bench
 |-- stack_clear (A, B)
```

### Makefile

القواعد المطلوبة: `$(NAME)`, `all`, `clean`, `fclean`, `re`, `bonus`. الـ Flags: `-Wall -Wextra -Werror` باستعمال `cc`، بدون relink.

---

## 17. Roadmap

| المرحلة | الإنجاز | الاختبار |
|---|---|---|
| 1 | فهم Doubly Linked List | رسم الروابط على الورق |
| 2 | `t_node`, `t_stack`, `t_ctx` | شرح كل Field |
| 3 | Initialization | Stack فارغ صحيح |
| 4 | push / pop / clear | 0 و 1 و 2 و 5 Nodes |
| 5 | العمليات | طباعة الـ Stack من `top` ومن `bottom` |
| 6 | Parsing | جدول الأخطاء |
| 7 | Indexing | سوالب و `INT_MIN` و `INT_MAX` |
| 8 | Disorder | مرتب = 0، معكوس = 100 |
| 9 | Simple | كل ترتيبات 3 و 5 عناصر |
| 10 | Medium | 100 و 500 |
| 11 | Complex | 100 و 500 |
| 12 | Adaptive و Bench | الحدود 0.2 و 0.5 |
| 13 | المقارنة | جدول عدد العمليات |
| 14 | الاختبار النهائي | Norminette و valgrind |
| 15 | README | المتطلبات أدناه |
| 16 | Bonus | checker |

أوامر الاختبار:

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
./push_swap --bench $ARG > /dev/null
valgrind --leak-check=full ./push_swap $ARG > /dev/null
norminette
```

### اقتراح تقسيم العمل

| المتعلم 1 | المتعلم 2 | معاً |
|---|---|---|
| Parsing | Stack و Operations | Structures |
| Medium | Complex | Adaptive |
| Bench | checker | Testing و README |

كل واحد يشرح للآخر ما كتبه، لأن الدفاع يشمل كل الكود.

### متطلبات README

- السطر الأول بخط مائل: `This project has been created as part of the 42 curriculum by <login1>, <login2>.`
- أقسام `Description` و `Instructions` و `Resources`.
- وصف استعمال AI: في أي مهام وأي أجزاء.
- شرح وتبرير الخوارزميات.
- مساهمة كل متعلم.

---

## 18. أسئلة للدفاع

1. لماذا Doubly Linked List وليس Singly؟
2. ماذا يحدث لـ `top` و `bottom` عند حذف آخر Node متبقية؟
3. هل يتغير `index` بعد `ra`؟ ولماذا؟
4. لماذا نفصل `op_apply` عن `op_exec`؟
5. لماذا لا نحتاج إلى `float` لحساب Disorder؟
6. لماذا `chunk_size` متناسب مع √n؟
7. كم Bit نحتاج لـ 500 عنصر؟
8. لماذا يجب أن يكون Radix LSD ‏Stable؟
9. ما الفرق بين Complexity الـ CPU و Complexity عدد العمليات؟
10. لماذا نحرر الذاكرة قبل `exit` عند الخطأ؟
