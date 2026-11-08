# system monitor paired with arduino-based display
# currently works only on windows
# to enable CPU and GPU temperature monitor run script with admin rights

# manual dependency installation is not required

from datetime import datetime
from enum import Enum
import subprocess
import ctypes
import sys

# communication parameters
BAUD = 38400
CONNECTION_TIMEOUT = 3
SERIAL_TIMEOUT = 2

# windows only
def is_admin() -> bool:
    try:
        return ctypes.windll.shell32.IsUserAnAdmin() != 0
    except AttributeError:
        return False
    except Exception:
        return False


def install_package(package, version = ''):
    if version != '':
        version = '==' + version
    subprocess.check_call([sys.executable, "-m", "pip", "install", package + version])


def install_and_import(package, version = ''):
    import importlib
    try:
        importlib.import_module(package)
    except ImportError:
        install_package(package, version)
    finally:
        globals()[package] = importlib.import_module(package)


# imports without installing dependencies manually
install_and_import('psutil')
install_and_import('serial')
import serial.tools.list_ports
if is_admin():
    install_and_import('WinTmp', '1.2.0')


def get_CPU_temp():
    if is_admin():
        return WinTmp.CPU_Temp()
    else:
        return 0.0


def get_GPU_temp():
    if is_admin():
        return WinTmp.GPU_Temp()
    else:
        return 0.0


# print(datetime.now().isoformat(sep=" ", timespec="seconds"))
# print(get_CPU_temp())
# print(get_GPU_temp())
# print(psutil.virtual_memory().percent)

class Comm():
    INIT = 'i'
    PING = 'p'
    SET_TIME = 't'
    REQUEST_DATA = 'r'
    SUCCESS = 's'
    SET_CPU_TEMP = 'C'
    SET_GPU_TEMP = 'G'
    SET_RAM_USAGE = 'R'
    ERR = 'e'
    ERR_ALREADY_INITIALIZED = "e1"


# returns state as string description
def describe_state(state):
    match state:
        case Comm.ERR:
            return "Unspecified ERROR"
        case Comm.ERR_ALREADY_INITIALIZED:
            return "Error: Already Initialized"
        case _:
            return state


def connect_serial_device(port):
    import time
    global ser

    try:
        ser = serial.Serial(port, BAUD, timeout=SERIAL_TIMEOUT)
        # wait for connection init
        time.sleep(CONNECTION_TIMEOUT)
    except (serial.SerialException, OSError):
        print(F"Error connecting to {port}")


def serial_connected():
    return 'ser' in globals()


def ping():
    try:
        start = datetime.now()
        ser.write(Comm.PING.encode())
        responce = ser.readline().strip().decode()
        end = datetime.now()
        if responce == Comm.PING:
            difference = end - start
            print("ping: " + str(difference.total_seconds()) + "ms")
            return True
        print("ping: timeout")
        return False
    except (serial.SerialException, OSError):
        print("ping: error")
        return False


# sends time in format YYYY:MM:DD:HH:MM:SS:
def send_time():
    ser.write(Comm.SET_TIME.encode())
    responce = ser.readline().strip().decode()
    if responce != Comm.REQUEST_DATA:
        print("Time setting command error")
        return False

    time = datetime.now().isoformat(sep=":", timespec="seconds")
    time = time.replace('-', ':')
    time += ':'
    ser.write(time.encode())
    responce = ser.readline().strip().decode()
    if responce != Comm.SUCCESS:
        print("Time setting data not delivered")
        return False


def send_number(command, number):
    ser.write(command.encode())
    responce = ser.readline().strip().decode()
    if responce != Comm.REQUEST_DATA:
        print(F"command '{command}' not recognised by device: ")
        return False

    ser.write((str(number) + "\n").encode())
    responce = ser.readline().strip().decode()
    if responce != Comm.SUCCESS:
        print(F"error sending data after: {command}")
        return False


def init():
    ser.write(Comm.INIT.encode())
    responce = ser.readline().strip().decode()
    if responce != Comm.SUCCESS:
        print("init error: " + decode_state(responce))
        return False
    return True


ports = serial.tools.list_ports.comports()

# direct Ardino device search
for port in ports:
    if "Arduino" in port.description:
        connect_serial_device(port.device)

# # search using init signal
if not serial_connected():
    print("trying to find Arduino board")
    for port in ports:
        print(F"ping {port.device}: {port.description}")
        connect_serial_device(port.device)
        if ping():
            break

if not serial_connected() or not ping():
    print("ERROR: Arduino board connection not estabilished")
    exit()

send_time()
init()

import time
while(1):
    send_number(Comm.SET_CPU_TEMP, int(get_CPU_temp())) # CPU TEMP SYNC
    time.sleep(0.33)
    send_number(Comm.SET_GPU_TEMP, int(get_GPU_temp())) # GPU TEMP SYNC
    time.sleep(0.33)
    send_number(Comm.SET_RAM_USAGE, psutil.virtual_memory().percent) # RAM USAGE SYNC
    time.sleep(0.33)