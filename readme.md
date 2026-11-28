# `termLog` 📝

### A lightweight Bash command logger written in C

`termLog` is a minimal Linux system programming project that automatically records commands executed in an interactive Bash terminal.

Built using **C, Linux system calls, and Bash scripting**, it integrates with Bash's `PROMPT_COMMAND` to log commands without replacing your shell or interfering with normal command execution.

---

## ✨ Features

- **Automatic command logging** — logs commands automatically before the next prompt appears.
- **Timestamped entries** — records the date and time of each command.
- **Exit status tracking** — captures the exit status of the previous command.
- **Working directory tracking** — records the directory in which a command was executed.
- **Persistent logging** — stores logs in `~/commands.log`.
- **Append-only logging** — new entries are appended without overwriting previous logs.
- **Lightweight** — implemented in C using low-level file operations.
- **Bash integration** — works with normal Bash commands, builtins, and shell navigation.
- **Shell-native execution** — commands execute normally in Bash; `termLog` only records them.

---

## 📸 Example

Running commands normally:

```bash
~ $ ls
~ $ cd coding
~/coding $ pwd
~/coding $ git status
```

`termLog` automatically records them in `~/commands.log`:

```text
[2026-11-28 09:22:54] | cwd=/home/user | exit=0 | command=ls
[2026-11-28 09:23:01] | cwd=/home/user | exit=0 | command=cd coding
[2026-11-28 09:23:05] | cwd=/home/user/coding | exit=0 | command=pwd
[2026-11-28 09:23:08] | cwd=/home/user/coding | exit=128 | command=git status
```

### Log format

Each entry follows this format:

```text
[TIMESTAMP] | cwd=WORKING_DIRECTORY | exit=EXIT_STATUS | command=COMMAND
```

| Field       | Description                               |
| ----------- | ----------------------------------------- |
| `TIMESTAMP` | Date and time when the command was logged |
| `cwd`       | Working directory of the command          |
| `exit`      | Exit status of the command                |
| `command`   | Command retrieved from Bash history       |

---

## 🏗️ Architecture

```mermaid
flowchart TD
    A[User executes command in Bash] --> B[Bash executes command normally]
    B --> C[Command finishes]
    C --> D[Bash invokes PROMPT_COMMAND]
    D --> E[__termLog_hook]
    E --> F[Capture exit status, command and cwd]
    F --> G[Invoke termLog]
    G --> H[C program formats log entry]
    H --> I[open with O_APPEND]
    I --> J[write to ~/commands.log]
    J --> K[starship_precmd]
    K --> L[Display next prompt]
```

### How it works

1. Bash executes the user's command normally.
2. When the command finishes, Bash executes `PROMPT_COMMAND`.
3. The `__termLog_hook` captures the previous exit status, the latest command from Bash history, and the current working directory.
4. The hook passes these values to the `termLog` executable.
5. The C program generates a timestamp using `time()` and `localtime()`.
6. The log file is opened with `O_APPEND`, ensuring entries are added at the end.
7. The entry is written using `write()`.
8. Starship updates the prompt.

---

## 🛠️ Tech Stack

- **C** — logging implementation
- **Bash** — shell integration and command tracking
- **Linux system calls** — `open()`, `write()`, `close()`
- **POSIX APIs** — `time()`, `localtime()`, `strftime()`
- **GCC** — compilation

---

## 📂 Project Structure

```text
termLog/
├── logfile.c       # C implementation of the logger
├── termLog         # Compiled executable
└── README.md
```

---

## 🚀 Installation

### 1. Clone the repository

```bash
git clone https://github.com/PRIYANSHUPAUL786125/commandLogLinux.git
cd commandLogLinux
```

### 2. Compile

```bash
gcc logfile.c -o termLog
```

### 3. Install the executable

```bash
mkdir -p ~/bin
cp termLog ~/bin/termLog
```

Ensure `~/bin` is included in your `PATH`:

```bash
export PATH="$HOME/bin:$PATH"
```

To make it permanent, add the above line to `~/.bashrc` if it isn't already present.

---

## ⚙️ Bash Configuration

Add the following function to your `~/.bashrc`:

```bash
__termLog_hook() {
    local last_status=$?
    local last_command

    last_command=$(history 1 | sed 's/^[ ]*[0-9]*[ ]*//')

    if [[ -n "$last_command" ]]; then
        termLog "$last_status" "$PWD" "$last_command"
    fi

    return "$last_status"
}
```

Configure `PROMPT_COMMAND` to execute the logger before updating your prompt:

```bash
PROMPT_COMMAND="__termLog_hook; starship_precmd"
```

> If you do not use Starship, you can use `PROMPT_COMMAND="__termLog_hook"` or preserve your existing prompt function.

Reload Bash configuration:

```bash
source ~/.bashrc
```

That's it! Your commands will now be logged automatically.

---

## 🧪 Manual Testing

The logger can also be invoked manually:

```bash
termLog 0 "$PWD" "manual test"
```

Arguments:

```text
termLog <exit_code> <cwd> <command>
```

| Argument    | Description                |
| ----------- | -------------------------- |
| `exit_code` | Exit status of the command |
| `cwd`       | Current working directory  |
| `command`   | Command to record          |

Check the log:

```bash
cat ~/commands.log
```

Follow logs in real time:

```bash
tail -f ~/commands.log
```

---

## 🔍 System Programming Concepts

This project explores practical concepts in Linux system programming:

- File descriptors
- File creation and permissions
- `open()` system call
- `write()` system call
- `close()` system call
- File access flags: `O_WRONLY`, `O_CREAT`, `O_APPEND`
- File permissions: `0644`
- Environment variables (`HOME`)
- Process exit status
- Bash environment and shell hooks
- C string formatting with `snprintf()`
- Time handling with `time()`, `localtime()` and `strftime()`
- Shell-to-C integration

---

## ⚠️ Current Limitations

- Command retrieval relies on Bash history.
- Commands that aren't recorded in history may not be logged correctly.
- Complex command lines, multiline commands, and multiple commands separated by operators may not be represented perfectly.
- The logger records command information but does not capture command output.
- Currently designed for interactive Bash sessions.

---

## 🔮 Future Improvements

- [ ] Handle partial writes safely.
- [ ] Validate `snprintf()` return values.
- [ ] Improve command capture for pipelines and compound commands.
- [ ] Support multiline commands.
- [ ] Add log rotation.
- [ ] Add configurable log file paths.
- [ ] Add filtering for sensitive commands.
- [ ] Add command duration tracking.
- [ ] Add log search and filtering utilities.
- [ ] Improve error handling and logging reliability.

---

## 🎯 Motivation

The goal of `termLog` was to explore Linux system programming by building something that interacts directly with my everyday development environment.

Instead of building another command-line utility that runs independently, this project integrates a C program into Bash and uses Linux file system operations to create a persistent record of terminal activity.

---

## 👨‍💻 Author

**Priyanshu Paul**

B.Tech Computer Science & Engineering
[NIT Silchar](https://www.nits.ac.in/)

- GitHub: [@PRIYANSHUPAUL786125](https://github.com/PRIYANSHUPAUL786125)

---

⭐ If you find this project interesting, consider starring the repository!
