## 🚀 How to Compile & Run

To compile the project, use the provided script:

```bash
chmod +x compile.sh
sudo ./compile.sh
```
Or manually:

  Requirements:
  
  1- C compiler (like gcc)
  
  Install this according to your package manager, for example for Debian based systems with root privilege:

  ```bash
    apt-get install -y gcc
  ```
  After instalation gcc (or any c compiler), it is time to compile the http_server.c and http_server-multi-thread.c file:
  
  To compile http_server.c , enter:
  ```bash
  gcc http_server.c -o http_server
  ```
  To compile http_server.c , enter:
  ```bash
  gcc http_server-multi-thread.c -o mt_http_server -l pthread
  ```
  
  It actually links the pthread libraries to the program.
  (You can do this with any compiler other than gcc)

  On some Unix systems, you may need to link the socket and nsl libraries into your programs that use Unix sockets. To do this, follow the instructions below:
  To compile http_server.c , enter:
  ```bash
  gcc http_server.c -o http_server -l nsl -l socket
  ```
  To compile http_server.c , enter:
  ```bash
  gcc http_server-multi-thread.c -o mt_http_server -l nsl -l socket -l pthread
  ```
After compiling, the (http_server) and (mt_http_server) executable files is ready for you.

## What is the difference between files (http_server) and (mt_http_server)?
  - In fact, file (mt_http_server) is a multi-threaded version of file (http_server). So it has better performance in serving.

  - Safe exit is implemented in the multithreaded version with GNU C Signals.

  - Also in the multithreaded version, client connection display is implemented.


You can proceed to set up programs according to their usage:

```bash
./http_server <HTML_file> <port>
```
OR
```bash
./mt_http_server <HTML_file> <port>
```
These programs (regardless of the regular or multi-threaded version) render the HTML file on all IPs assigned to your computer and the port you gave the program. At the beginning of the program, all IPs on your computer with the port you gave the program are displayed for you to use the program easily. (STDOUT).

If you are not connecting to any of the addresses (except loopbacks! :)) on another computer, check your firewall and routing settings.
You may also need to change some settings in SElinux (on some GNU/Linux distributions).

To test with normal access (non-root user), choose an open (unoccupied) port above 1024. Ports below 1024 require root privilege access to listen.

A simple HTML file for testing is also included in this repository. You can use it for testing or, if you know HTML yourself, write a similar file.
for example:
```bash
./http_server sample.html 80
```
OR
```bash
./mt_http_server sample.html 80
```
You can see the result in a regular browser by entering one of the addresses written at the beginning of the program.

These programs may not be able to perform server-side processing or rendering for CSS, JavaScript, or PHP.
The goal of this release is to understand how to write a web server in C.

To access These programs file from anywhere, you can add the executable(s) file to your shell PATH.
## Mehmet Lotfi
## Youtube  Channel : @Khorshid_Computer
## Telegram Channel : @Source_Code_Store