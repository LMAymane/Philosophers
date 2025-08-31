# 🧘 Philosophers

> A classic concurrency challenge from the 1337/42 curriculum exploring **multithreading**, **synchronization**, and **resource sharing**.

---

## 📖 Overview

The **Dining Philosophers Problem** is a famous exercise in concurrent programming.  
It demonstrates how multiple processes (philosophers) can safely compete for shared resources (forks) without causing **deadlocks**, **race conditions**, or **starvation**.

- Philosophers sit around a round table.
- They alternate between **thinking**, **eating**, and **sleeping**.
- To **eat**, each philosopher needs two forks (one on the left, one on the right).
- Forks are shared between neighbors → this creates a synchronization problem.

---

## 🎯 Objectives

- Implement a **multithreaded simulation** using **pthread**.
- Ensure:
  - No **data races**  
  - No **deadlocks**  
  - Philosophers do not **starve**
- Respect timing rules for eating, sleeping, and dying.

---

## 🛠️ Requirements

- **Language:** C  
- **Threads:** POSIX `pthread`  
- **Mutexes:** for forks and output synchronization  
- Each philosopher is represented as a **thread** cycling through:  

```mermaid
flowchart TD
    A[Thinking 🧠] --> B[Taking Forks 🍴]
    B --> C[Eating 🍝]
    C --> D[Sleeping 😴]
    D --> A
```

## 📌 Example Output

```
0 1 is thinking
5 2 has taken a fork
5 2 has taken a fork
5 2 is eating
8 1 has taken a fork
8 1 has taken a fork
8 1 is eating
...
```
If a philosopher doesn’t eat in time:

```
120 3 died
```

## 🚦 Usage

### 🔨 Compile
```
make
```

### ▶️ Run
```
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

### Example
```
./philo 5 800 200 200
```
5 → number of philosophers

800 → time to die (ms)

200 → time to eat (ms)

200 → time to sleep (ms)

Optional: [number_of_times_each_philosopher_must_eat]

## ⚡ Challenges

Avoiding deadlocks (e.g., if all philosophers pick up one fork).

Handling race conditions when updating logs and states.

Managing time precision to ensure fairness.

## 🧩 Key Learnings

Multithreading with pthread_create, pthread_join

Synchronization using mutexes

Deadlock avoidance strategies (ordering forks, odd/even rules)

Time management with gettimeofday

## 🎓 About

This project is part of the 1337 (42 Network) curriculum.
It strengthens understanding of operating systems, concurrency, and resource synchronization.
