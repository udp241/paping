# paping

TCP ping for Windows and Linux. Connects to a host on a given port over and over and prints how long each connect took, then shows min/max/average stats when it stops. Based on paping 1.5.5.

## Usage

```
paping -p <port> [options] <host>
```

| Option | Description |
|---|---|
| `-p, --port N` | TCP port, required |
| `-c, --count N` | Number of checks. Without it, it runs until Ctrl+C |
| `-t, --timeout` | Timeout in ms, default 1000 |
| `--nocolor` | Turn off colored output |

```
paping -p 443 google.com
paping -p 22 -c 5 192.168.1.1
paping -p 3389 -t 500 --nocolor 10.0.0.20
```

## Build

`make` on Linux, `mingw32-make` on Windows. Or by hand:

MinGW:
```
g++ src/*.cpp src/gettimeofday.c -o paping.exe -O2 -s -static -lws2_32
```

Linux / macOS:
```
g++ src/*.cpp -o paping -O2
```

Discord: https://discord.gg/icmp
Telegram: https://t.me/ncahq
