# system monitor paired with arduino-based display
# currently works only on windows
# to enable CPU and GPU temperature monitor run script with admin rights

# manual dependency installation is not required

from datetime import datetime
from enum import Enum
import subprocess
import ctypes
import sys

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


print(datetime.now().isoformat(sep=" ", timespec="seconds"))
print(get_CPU_temp())
print(get_GPU_temp())
print(psutil.virtual_memory().percent)


# communication with arduino
COM = ""
BAUD = 9600

class Comm():
    INIT = 'i'
    RECEIVED = 'r'

def readserial(comport, timeout = 0.1):
    import time
    ser = serial.Serial(comport, BAUD, timeout=timeout)         # 1/timeout is the frequency at which the port is read
    time.sleep(timeout)
    data = ser.readline().strip().decode()
    print(data)
    return data


ports = serial.tools.list_ports.comports()

# direct Ardino device search
for port in ports:
    if "Arduino" in port.description:
        COM = port.device

print(COM)

# search using init signal
if COM == "":
    print("trying to find Arduino board")
    for port in ports:
        print(F"listening for init signal at {port.device}: {port.description}")
        try:
            responce = readserial(port.device, timeout=2)
            if responce != Comm.INIT:
                continue
        except (serial.SerialException, OSError):
            continue
        COM = port.device
        break

print(COM)