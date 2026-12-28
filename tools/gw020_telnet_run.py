#!/usr/bin/env python3
"""Run shell commands over the GW020 telnet root access (192.168.1.1:23).

Connects, logs in with admin / <console password>, enters cmsCli -> sh (uid 0)
and runs the given command(s), printing the output.

Usage:
    python3 gw020_telnet_run.py 'cat /proc/self/status | grep Uid'
    python3 gw020_telnet_run.py 'ps' 'iptables -L LAN_DROP_CHAIN -n'

Pass the console password with the GW020_PASS environment variable (it is the
password set in doc/gw020-telnet-root-guide.md step 3).
"""
import os
import re
import socket
import sys
import time

HOST = os.environ.get('GW020_HOST', '192.168.1.1')
PORT = int(os.environ.get('GW020_PORT', '23'))
USER = os.environ.get('GW020_USER', 'admin')
PASS = os.environ.get('GW020_PASS', 'your_new_password')


def strip_iac(b):
    """Remove telnet IAC negotiation sequences."""
    return re.sub(rb'\xff[\xfa-\xff].*?\xff\xf0|\xff[\xfb-\xfe].', b'', b, flags=re.S)


class Telnet:
    def __init__(self):
        self.s = socket.create_connection((HOST, PORT), timeout=5)
        self.s.settimeout(0.2)

    def read_until(self, pat, dur=6):
        b = b''
        t0 = time.time()
        while time.time() - t0 < dur:
            try:
                d = self.s.recv(4096)
                if not d:
                    break
                b += d
            except socket.timeout:
                pass
            if pat in strip_iac(b):
                break
        return strip_iac(b)

    def send(self, data):
        if isinstance(data, str):
            data = data.encode()
        self.s.sendall(data + b'\r\n')

    def login(self):
        b = self.read_until(b'Login:', 5)
        if b'Login:' not in b:
            raise RuntimeError('no Login: banner: %r' % b[-200:])
        self.send(USER)
        b = self.read_until(b'Password:', 3)
        if b'Password:' not in b:
            raise RuntimeError('no Password: prompt: %r' % b[-200:])
        self.send(PASS)
        b = self.read_until(b'> ', 4)
        if b' > ' not in b:
            raise RuntimeError('cmsCli login failed: %r' % b[-200:])
        self.send('sh')
        b = self.read_until(b'# ', 4)
        if b'# ' not in b:
            raise RuntimeError('no shell: %r' % b[-200:])

    def run(self, cmd, idle=1.0):
        self.send(cmd)
        out = b''
        t0 = time.time()
        while time.time() - t0 < idle:
            try:
                d = self.s.recv(4096)
                if d:
                    out += d
                    t0 = time.time()
            except socket.timeout:
                pass
        return strip_iac(out).decode('utf-8', 'replace')

    def close(self):
        try:
            self.s.close()
        except Exception:
            pass


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    t = Telnet()
    try:
        t.login()
        for cmd in sys.argv[1:]:
            print('$ ' + cmd)
            print(t.run(cmd))
    finally:
        t.close()


if __name__ == '__main__':
    main()
