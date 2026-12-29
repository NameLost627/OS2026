# 操作系统实验报告

## 实验基本信息

** 实验名称 ** | Lab6: 进程调度
** 小组成员 ** | 2213633-翟玉坤、2312149-李朝顺
** 完成日期 ** | 2026/12/25

### 小组分工
**练习分工**
| 成员 | 负责的练习/模块 |成员 负责的练习/模块
| 2213633-翟玉坤 | 完成调度器框架准备,RR调度算法等功能模块实现 |
| 2312149-李朝顺 | 完成实验报告撰写与结果记录 |

**实验报告分工**
| 成员 | 负责的实验报告部分 |
| 2213633-翟玉坤 | 实验内容与实现、测试与验证、提示词迭代与代码运行情况记录 |
| 2312149-李朝顺 | 实验整体逻辑分析、练习解答、实验总结与收获 |

## 一、实验目的

本实验的主要目的是：

1. 理解操作系统的调度管理机制
2. 熟悉 ucore 的系统调度器框架，实现缺省的Round-Robin 调度算法
3. 基于调度器框架实现一个(Stride Scheduling)调度算法来替换缺省的调度算法

## 二、实验环境
你们使用的 AI 工具：
*   2213633-翟玉坤：DeepSeek Harness | DeepSeek-V4.1-Flash
*   2312149-李朝顺：DeepSeek Harness | DeepSeek-V4.1-Flash

## 三、实验整体逻辑分析
### 2.1 本章节的逻辑主线
本章节的主要内容是实现进程调度，熟悉ucore的系统调度器框架以及基于此框架实现Round-Robin 调度算法，并进一步完成Stride调度算法。

### 2.2 功能的逐步实现
本次实验需要先完成调度器框架准备，更新一些现有函数，为后续调度实现准备，之后实现Round Robin 调度算法，并进一步实现Stride Scheduling 调度算法。

## 四、实验内容与实现

### 功能模块：调度器框架准备、代码更新与理解

#### 任务1：更新进程控制块初始化

**负责人：** [2312149-李朝顺]

#### 模块功能描述

**需要实现/修改的函数：**

```c
static struct proc_struct *alloc_proc(void);
```

**功能说明：**

初始化调度器使用的 rq、run_link、time_slice、lab6_run_pool、lab6_stride 和 lab6_priority 字段，使新建进程进入调度框架前具有确定的初始状态。

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

现在请完成第一个任务，更新proc.c文件中的alloc_proc：

## 操作要求：
- 在//lab6 function1-1 update alloc_proc: also initialize the lab6 fields下方修改现有函数。
- 无关的文件和代码不做任何改动。

## 实现要求：
- 需要初始化调度器使用的 rq、run_link、time_slice、lab6_run_pool、lab6_stride 和 lab6_priority 字段，使新建进程进入调度框架前具有确定的初始状态。

## 实现提示：
- 不能删除或改写前序实验对其他进程控制块字段的初始化，
- 调度字段必须与 struct proc_struct 的实际定义一致，
- 链表节点和斜堆节点不能保留未定义内容，
- 初始化逻辑不能提前把进程加入运行队列。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
本部分需要在下一部分的部分完成后才可顺利编译运行并知道实际结果。

---

#### 任务2：更新时钟中断处理

**负责人：** [2312149-李朝顺]

#### 模块功能描述

**需要实现/修改的函数：**

```c
void interrupt_handler(struct trapframe *tf);
```

**功能说明：**

IRQ_S_TIMER 分支需要重新设置下一次时钟事件、更新时钟计数，并通过 sched_class_proc_tick(current) 将时钟节拍交给当前调度类处理，使 RR 或 Stride 能够更新进程时间片和 need_resched。

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

现在请完成第二个任务，更新Lab6的trap.c文件中的interrupt_handler：

## 操作要求：
- 在//lab6 function1-2 update interrupt_handler下方修改现有函数。
- 无关的文件和代码不做任何改动。

## 实现要求：
- 更新后的IRQ_S_TIMER 分支需要重新设置下一次时钟事件、更新时钟计数，并通过 sched_class_proc_tick(current) 将时钟节拍交给当前调度类处理，使 RR 或 Stride 能够更新进程时间片和 need_resched。

## 实现提示：
- 不能删除其他中断原因的处理逻辑，
- 不能在中断处理函数中直接写死某一种调度算法，
- 需要保持时钟事件能够持续触发，并在 current 有效时调用调度框架提供的节拍接口。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
本部分需要在下一部分的部分完成后才可顺利编译运行并知道实际结果。

---

#### 任务3：理解调度器框架的实现

**负责人：** [2312149-李朝顺]

##### 调度类结构体分析：解释 struct sched_class 中每个函数指针的作用和调用时机，并分析为什么需要使用函数指针组织这些调度接口，而不是直接实现固定的调度函数。

    const char *name; // 作为调度类名称，用于识别调度类，会在sched_init()中调用
    void (*init)(struct run_queue *rq); // 用于初始化调度类所需的数据结构，在sched_init() 设置好 rq 和 max_time_slice 后调用
    void (*enqueue)(struct run_queue *rq, struct proc_struct *proc); // 用于把可运行进程插入运行队列，wakeup_proc() 唤醒非当前进程或schedule() 将当前仍处于 PROC_RUNNABLE 的进程重新入队时调用
    void (*dequeue)(struct run_queue *rq, struct proc_struct *proc); // 用于把进程从运行队列移除，schedule() 调用 pick_next() 选中进程后调用
    struct proc_struct *(*pick_next)(struct run_queue *rq); // 用于从运行队列选出下一个应运行的进程，schedule() 选择下一个进程时调用
    void (*proc_tick)(struct run_queue *rq, struct proc_struct *proc); // 用于处理时钟节拍，时钟中断中通过 sched_class_proc_tick(current) 对非 idle 进程调用


##### 运行队列结构体分析：比较 lab5 和 lab6 中 struct run_queue 的差异，说明为什么 lab6 的运行队列需要同时支持链表和斜堆两种数据结构。
差异：lab5 中 run_queue 主要仅包含单链表 run_list、proc_num 等简单字段；lab6 增加了 struct sched_class *sched_class、int max_time_slice、int rr_num，以及用于 Stride 调度的斜堆节点 struct skew_heap_entry lab6_run_pool与对应链表 run_list。
· 同时支持链表和斜堆的原因：RR 调度只需按 FIFO 顺序遍历/摘取链表节点，双向链表即可 O(1) 插入删除；而 Stride 调度每次需要选出 stride 最小的进程，使用斜堆可将 pick_next/插入维护优化至均摊 O(log n)，避免 O(n) 扫描。将两者统一放在 run_queue 中，既能让不同调度类按需选用数据结构，又能由框架统一管理队列状态与 proc_num。


##### 调度器框架函数分析：分析 sched_init()、wakeup_proc() 和 schedule() 在 lab6 中的实现变化，说明这些函数如何与具体的调度算法解耦。
sched_init()：初始化 rq，绑定默认调度类 rq.sched_class = &default_sched_class，并调用 rq.sched_class->init(&rq)。
· wakeup_proc()：将进程状态置为 PROC_RUNNABLE，并通过 rq.sched_class->enqueue(&rq, proc) 入队，而非直接操作特定算法链表。
· schedule()：检查并处理 need_resched，若当前进程仍可运行则通过 dequeue/enqueue 维护队列，调用 rq.sched_class->pick_next(&rq) 选出下一进程，再执行 proc_run(next) 切换上下文。
· 解耦方式：所有核心函数均只依赖 struct sched_class 抽象接口指针，不直接出现 RR 或 Stride 的具体数据结构操作；切换算法只需替换 default_sched_class 指向的实现即可。


##### 调度类初始化流程：描述从内核启动到调度器初始化完成的完整流程，并分析 default_sched_class 如何与调度器框架建立关联。
1. 内核启动进入 kern_init() / proc_init()，初始化进程子系统。
2. 调用 sched_init() 初始化全局运行队列 rq。
3. 设置 rq.sched_class = &default_sched_class，建立框架与默认算法类的关联。
4. 调用 rq.sched_class->init(&rq)，由具体算法初始化内部队列结构（如初始化 run_list 或斜堆池）。
5. 创建 idle 进程与 init 进程并入队，完成调度器就绪，随后进入 cpu_idle/schedule 开始调度。
关联机制：default_sched_class 是在 default_sched.c/sched.h 中导出的 struct sched_class 实例，sched_init() 通过指针赋值挂载到 rq.sched_class，实现运行时多态调用。


##### 进程调度流程：绘制完整的进程调度流程图，包括时钟中断触发、proc_tick 被调用、schedule() 执行以及调度类各接口的调用顺序，并解释 need_resched 标志在调度过程中的作用。
need_resched 是“延迟重调度”标志：中断或内核路径中不直接强行切换上下文，而是置位 need_resched = 1；在中断返回或安全调度点统一检查该标志并调用 schedule()，避免在不可抢占临界区/中断上半部直接切换导致状态不一致。


##### 调度算法切换机制：分析添加新的调度算法（如 Stride）时需要修改哪些代码，并说明当前的框架设计为什么便于切换调度算法。
需修改的代码：实现新的算法函数并定义新的 struct sched_class 实例；在调度器初始化处将 default_sched_class 指向新调度类；必要时在 alloc_proc 和 run_queue 中准备好该算法所需字段。
· 便于切换的原因：框架通过 sched_class 统一接口调用算法，调度核心流程与数据结构解耦，新增算法无需改动 schedule()/wakeup_proc() 等公共逻辑，只需替换接口实现并绑定调度类。


### 功能模块：Round Robin 调度算法

**负责人：** [2213633-翟玉坤]

#### 模块功能描述

**需要实现/修改的函数：**

```c
static void RR_init(struct run_queue *rq);
static void RR_enqueue(struct run_queue *rq, struct proc_struct *proc);
static void RR_dequeue(struct run_queue *rq, struct proc_struct *proc);
static struct proc_struct *RR_pick_next(struct run_queue *rq);
static void RR_proc_tick(struct run_queue *rq, struct proc_struct *proc);
```

**功能说明：**
本模块是Round Robin 调度算法实现，
RR_init负责初始化运行队列，
RR_enqueue和RR_dequeue负责维护可运行进程，
RR_pick_next负责选择队首进程，
RR_proc_tick负责消耗当前进程的时间片。

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

现在请完成第三个任务，在Lab6的default_sched.c文件实现以下函数：
static void RR_init(struct run_queue *rq);
static void RR_enqueue(struct run_queue *rq, struct proc_struct *proc);
static void RR_dequeue(struct run_queue *rq, struct proc_struct *proc);
static struct proc_struct *RR_pick_next(struct run_queue *rq);
static void RR_proc_tick(struct run_queue *rq, struct proc_struct *proc);

## 操作要求：
- 在//lab6 function2 YOUR CODE下方实现要求函数。
- 无关的文件和代码不做任何改动。

## 实现要求：
- 实现的Round Robin 调度模块需要完整处理运行队列初始化、可运行进程入队和出队、下一进程选择，以及时钟中断到来后的时间片更新和重新调度标记。
RR_init负责初始化运行队列，RR_enqueue和RR_dequeue负责维护可运行进程，RR_pick_next负责选择队首进程，RR_proc_tick负责消耗当前进程的时间片。
实现完成后还需要定义default_sched_class，将这些函数接入统一调度框架。
- RR 调度器通过default_sched_class向通用调度框架提供初始化、入队、出队、选择下一进程和处理时钟节拍五项操作。
RR_pick_next应在队列非空时返回下一个可运行进程，在队列为空时返回NULL。
其余函数应在不破坏框架状态的前提下完成各自操作。

## 实现提示：
- 实现时应正确维护运行队列、进程所属队列、进程数量和时间片等状态，并使用框架提供的链表、进程转换宏和断言等机制，
需要妥善处理空队列、重复入队、时间片无效或耗尽以及空闲进程等边界情况，
修改队列时，run_link、rq和proc_num必须保持一致，时间片耗尽时还应正确设置need_resched。
- 整个功能模块可以借助的接口函数、结构体、数据结构包括：
sched.h中的struct sched_class和struct run_queue、proc.h中的struct proc_struct，并使用list_init()、list_add_before()、list_del_init()、list_next()、list_empty()、le2proc()和assert()等已有接口，
run_list、proc_num、max_time_slice、run_link、rq、time_slice和need_resched等字段共同记录 RR 调度过程中的状态。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
经过 [1] 次迭代，该模块最终：
- ✅ 编译通过
- ✅ 所有相关测试通过
- ✅ 功能符合预期

---

#### 问答部分

##### 比较一个在lab5和lab6中均存在但实现不同的函数，说明为什么需要这一改动，以及不修改可能产生的问题。
- alloc_proc函数：lab5 中 alloc_proc 只初始化基本进程字段；lab6 增加了调度器框架与 Stride 调度，需要在 alloc_proc 中额外初始化调度相关字段，如 rq = NULL、run_link 链表节点、time_slice = 0、lab6_stride = 0、lab6_priority = 1、lab6_run_pool 斜堆节点等。
为什么需要改动：lab6 进程入队、出队和选择最小 stride 依赖这些字段及 sched_class 接口，必须保证新进程初始状态合法。
不修改可能产生的问题：未初始化字段会保留随机值，导致 enqueue 时 run_link/斜堆节点指向非法地址、破坏运行队列链表或斜堆结构，造成内核崩溃；time_slice、lab6_stride、priority 异常还会导致时间片计算错误、除零或调度异常。

##### 描述你的提示词让 AI 生成的 RR 调度模块如何实现各项调度接口，解释关键链表操作和边界情况的处理方式。
- RR_init：初始化 run_queue 的 run_list 链表头，并初始化 proc_num、rr_num、max_time_slice 等字段。
RR_enqueue：检查进程尚未入队后，将 time_slice 重置为 max_time_slice，把 proc->run_link 插入 rq->run_list，设置 proc->rq = rq，rq->proc_num++；边界上避免重复入队破坏链表。
RR_dequeue：若进程在队列中，用 list_del_init(&proc->run_link) 从链表摘除，递减 proc_num，并置 proc->rq = NULL；边界上空队列或已出队进程不重复删除。
RR_pick_next：若 list_empty(&rq->run_list) 为空则返回 NULL；否则取链表首个节点 le = list_next(&rq->run_list)，通过 le2proc(le, run_link) 返回对应进程。
RR_proc_tick：当前进程 time_slice--，减至 <= 0 时置 proc->need_resched = 1，触发重调度并重置时间片。

##### 分析 Round Robin 调度算法的优缺点，并讨论时间片大小对系统性能的影响。
- 优点：实现简单、公平性好，就绪进程轮流执行，不会出现长进程饥饿，交互响应较稳定。
缺点：不区分进程优先级和类型，CPU 密集型与 I/O 密集型无差别对待；时间片过小时上下文切换开销大；无法按权重分配 CPU。
时间片大小影响：
时间片过小：上下文切换和调度开销占比过高，CPU 有效利用率下降，吞吐量降低；
时间片过大：RR 退化为先来先服务，交互进程等待时间变长，响应延迟增大，公平性下降。
因此需在响应延迟与切换开销之间折中。

##### 如果要让 AI 生成支持优先级的 RR 调度器，你会如何修改提示词？当前生成的实现是否支持多核调度？如果不支持，提示词还需要增加哪些要求？
- 修改提示词：要求按 priority 组织多级就绪队列或按优先级排序插入；enqueue 按优先级入队，pick_next 优先选择高优先级进程；规定高优先级时间片配额，并对低优先级队列采用老化/降级策略防止饥饿。
当前是否支持多核：不支持。当前实现仅维护单一全局/默认 run_queue，没有 per-CPU 队列、并发锁、CPU 亲和性与核间负载均衡。
提示词需增加的要求：per-CPU 运行队列结构、自旋锁/关中断保护共享队列和 PCB 状态、CPU 亲和性与进程迁移限制、核间负载均衡、IPI 触发重调度、多核下 need_resched 同步机制。


### 功能模块：Stride Scheduling 调度算法

**负责人：** [2213633-翟玉坤]

#### 模块功能描述

**需要实现/修改的函数：**

```c
static int proc_stride_comp_f(void *a, void *b);
static void stride_init(struct run_queue *rq);
static void stride_enqueue(struct run_queue *rq, struct proc_struct *proc);
static void stride_dequeue(struct run_queue *rq, struct proc_struct *proc);
static struct proc_struct *stride_pick_next(struct run_queue *rq);
static void stride_proc_tick(struct run_queue *rq, struct proc_struct *proc);
```

**功能说明：**
本模块是Stride 调度实现
proc_stride_comp_f负责比较两个进程的 stride，
stride_init负责初始化运行队列，
stride_enqueue和stride_dequeue负责维护可运行进程，
stride_pick_next负责选择当前 stride 最小的进程并更新其 stride，
stride_proc_tick负责更新时间片和重新调度标记。

#### 最终提示词

以下是经过迭代优化后，最终成功实现该功能的提示词：

````markdown

现在请完成最后一个任务，在Lab6的default_sched_stride.c文件实现以下函数：
static int proc_stride_comp_f(void *a, void *b);
static void stride_init(struct run_queue *rq);
static void stride_enqueue(struct run_queue *rq, struct proc_struct *proc);
static void stride_dequeue(struct run_queue *rq, struct proc_struct *proc);
static struct proc_struct *stride_pick_next(struct run_queue *rq);
static void stride_proc_tick(struct run_queue *rq, struct proc_struct *proc);

## 操作要求：
- 在//lab6 function3 YOUR CODE下方实现要求函数。
- 无关的文件和代码不做任何改动。

## 实现要求：
- proc_stride_comp_f负责比较两个进程的 stride，stride_init负责初始化运行队列，
stride_enqueue和stride_dequeue负责维护可运行进程，
stride_pick_next负责选择当前 stride 最小的进程并更新其 stride，stride_proc_tick负责更新时间片和重新调度标记。
实现完成后还需要定义stride_sched_class，将这些函数接入现有调度框架。
- Stride 调度器通过stride_sched_class提供初始化、入队、出队、选择下一进程和处理时钟节拍五项操作。
stride_pick_next应返回当前 stride 最小的可运行进程，运行队列为空时返回NULL，
其余接口应正确维护进程时间片及运行队列状态，使通用调度框架无须了解 Stride 的内部实现。

## 实现提示：
- 生成的实现应根据进程优先级维护 stride 和步长，并正确处理无符号整数溢出、优先级为零、空运行队列、时间片耗尽和运行队列状态同步等情况。
使用斜堆时，应保持lab6_run_pool、rq和proc_num等状态一致，选择进程后，应按照优先级更新其 stride。
- 整个功能模块可以借助的接口函数、结构体、数据结构包括：
可以使用sched.h中的struct sched_class和struct run_queue、proc.h中的struct proc_struct，
以及skew_heap_insert()、skew_heap_remove()、skew_heap_init()、le2proc()和assert()等已有接口。
lab6_run_pool、lab6_stride、lab6_priority、time_slice、need_resched和BIG_STRIDE共同决定 Stride 调度器的队列组织与调度结果。

````

#### 实现迭代过程

本模块的实现经历了 [1] 次迭代，过程如下：

---

##### 第一次迭代

**最终结果：**
经过 [1] 次迭代，该模块最终：
- ✅ 编译通过
- ✅ 所有相关测试通过
- ✅ 功能符合预期

---

#### 问答部分

##### 为什么 Stride 算法中，经过足够多的时间片之后，每个进程分配到的时间片数目和优先级成正比？
- Stride 算法中每个进程的步长为：
stride = BIG_STRIDE / priority
每次调度选择当前 stride 最小的进程运行，运行一个时间片后将其 stride 增加自身步长。优先级越大，步长越小，越频繁被选中。
经过足够多时间片后，各进程累计的 stride 增长量趋于相等，设为常数 C。若进程 i 获得的时间片数为 N_i，则：
N_i ×（BIG_STRIDE ÷ priority_i）≈ C
因此：
N_i 正比于 priority_i
即分配到的 CPU 时间片数目与优先级成正比。

## 五、测试与验证

**测试截图：**

![验证](MakeGrade.png)

## 六、实验总结与收获

### 对操作系统的理解

1. 列出你们认为本实验中重要的知识点，以及与对应的OS原理中的知识点，并简要说明二者的含义、关系和差异。
（1）PCB 初始化与字段扩展：对应 OS 原理中的进程控制块。原理中 PCB 是进程存在的唯一标志；实验中用 proc_struct 具体承载上下文、调度字段和队列节点。差异在于原理偏概念，实验需保证字段正确初始化，否则会破坏链表或斜堆结构。
（2）调度器框架：对应 OS 原理中的调度机制与策略分离。原理强调调度机制与算法解耦；实验通过函数指针结构体实现多态，方便 RR 与 Stride 算法切换。
（3）RR/Stride 调度与 run_queue：对应时间片轮转与比例公平调度。原理仅描述调度规则；实验需用双向链表支持 RR、用斜堆支持 Stride 最小 stride 选择，并处理空队列、重复入队、出队置空等边界及 O(log n) 复杂度优化。
（4）时钟中断与 need_resched/schedule：对应时钟中断、抢占与上下文切换。原理说明时间片计时与调度触发；实验中时钟中断调用 proc_tick，耗尽时间片后仅置 need_resched=1，在安全调度点由 schedule() 统一切换，避免中断上半部直接切上下文。


2. 列出你们认为OS原理中很重要，但在本实验中没对应的知识点。
虚拟内存管理：页表映射、TLB 刷新、缺页异常处理、页面置换算法。
文件系统：VFS 抽象层、inode/dentry 缓存、目录项管理及磁盘调度算法。
进程间通信：管道、消息队列、共享内存、信号量等完整内核实现。
死锁处理：死锁预防、银行家算法避免、资源分配图检测与恢复。
多核 SMP 调度与实时调度：per-CPU 运行队列、CPU 亲和性、核间负载均衡、IPI 重调度，以及 EDF/RM 等实时调度策略。
用户态/内核态完整隔离与系统调用安全机制：系统调用参数校验、用户地址空间访问保护及权限边界检查细节。


### AI 协作开发的经验

· 从本学期的这几次实验中，我了解了一个OS是如何从一个最小可执行内核一步步完善和扩展的，也从本学期的实验中了解到了如何与AI协作开发的经验，相信这对自己会是一次非常有价值的收获。