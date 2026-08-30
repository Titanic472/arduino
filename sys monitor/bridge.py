# system monitor paired with arduino-based display
# currently works only on windows
# to enable CPU and GPU temperature monitor run script with admin rights

# manual dependency installation is not required

from datetime import datetime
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


def install_and_import(package, version = ''):
    if version != '':
        version = '==' + version
    import importlib
    try:
        importlib.import_module(package)
    except ImportError:
        subprocess.check_call([sys.executable, "-m", "pip", "install", package + version])
    finally:
        globals()[package] = importlib.import_module(package)


# imports without installing dependencies manually
install_and_import('psutil')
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