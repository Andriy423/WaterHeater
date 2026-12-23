SHELL := cmd.exe
CYGWIN=nontsec
export PATH := C:\ProgramData\Oracle\Java\javapath;C:\Program Files\Python312\Scripts\;C:\Program Files\Python312\;C:\Program Files\Common Files\Oracle\Java\javapath;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Program Files\dotnet\;C:\Program Files\Microsoft SQL Server\150\Tools\Binn\;C:\Program Files (x86)\dotnet\;C:\Program Files (x86)\AMD\ATI.ACE\Core-Static;C:\Program Files\NVIDIA Corporation\NVIDIA app\NvDLISR;C:\Program Files\nodejs\;C:\ProgramData\chocolatey\bin;C:\WINDOWS\system32;C:\WINDOWS;C:\WINDOWS\System32\Wbem;C:\WINDOWS\System32\WindowsPowerShell\v1.0\;C:\Program Files\GitExtensions\;C:\Program Files\Git\cmd;C:\Program Files (x86)\NVIDIA Corporation\PhysX\Common;C:\Users\Андрей\AppData\Local\Microsoft\WindowsApps;C:\Users\Андрей\IntelliJ IDEA 2024.2.1\bin;C:\Users\Андрей\AppData\Local\GitHubDesktop\bin;C:\Users\Андрей\AppData\Local\Programs\Microsoft VS Code\bin;C:\Program Files (x86)\Common Files\Hilscher GmbH\TLRDecode;C:\Program Files\JetBrains\PyCharm 2025.3.2.1\bin;C:\Users\Андрей\AppData\Local\Microsoft\WindowsApps;C:\Users\Андрей\IntelliJ IDEA 2024.2.1\bin;C:\Users\Андрей\AppData\Local\GitHubDesktop\bin;C:\Users\Андрей\AppData\Local\Programs\Microsoft VS Code\bin;C:\Program Files (x86)\Common Files\Hilscher GmbH\TLRDecode;C:\Program Files\JetBrains\PyCharm 2025.3.2.1\bin;C:\Program Files\BR\AS411\bin-en\4.11;C:\Program Files\BR\AS411\bin-en\4.10;C:\Program Files\BR\AS411\bin-en\4.9;C:\Program Files\BR\AS411\bin-en\4.8;C:\Program Files\BR\AS411\bin-en\4.7;C:\Program Files\BR\AS411\bin-en\4.6;C:\Program Files\BR\AS411\bin-en\4.5;C:\Program Files\BR\AS411\bin-en\4.4;C:\Program Files\BR\AS411\bin-en\4.3;C:\Program Files\BR\AS411\bin-en\4.2;C:\Program Files\BR\AS411\bin-en\4.1;C:\Program Files\BR\AS411\bin-en\4.0;C:\Program Files\BR\AS411\bin-en
export AS_BUILD_MODE := BuildAndTransfer
export AS_VERSION := 4.11.2.75
export AS_WORKINGVERSION := 4.11
export AS_COMPANY_NAME :=  
export AS_USER_NAME := Андрей
export AS_PATH := C:/Program Files/BR/AS411
export AS_BIN_PATH := C:/Program Files/BR/AS411/bin-en
export AS_PROJECT_PATH := C:/AS\ projects/Heater
export AS_PROJECT_NAME := WaterHeater
export AS_SYSTEM_PATH := C:/Program\ Files/BR/AS/System
export AS_VC_PATH := C:/Program\ Files/BR/AS411/AS/VC
export AS_TEMP_PATH := C:/AS\ projects/Heater/Temp
export AS_CONFIGURATION := Config1
export AS_BINARIES_PATH := C:/AS\ projects/Heater/Binaries
export AS_GNU_INST_PATH := C:/Program\ Files/BR/AS411/AS/GnuInst/V4.1.2
export AS_GNU_BIN_PATH := C:/Program\ Files/BR/AS411/AS/GnuInst/V4.1.2/4.9/bin
export AS_GNU_INST_PATH_SUB_MAKE := C:/Program Files/BR/AS411/AS/GnuInst/V4.1.2
export AS_GNU_BIN_PATH_SUB_MAKE := C:/Program Files/BR/AS411/AS/GnuInst/V4.1.2/4.9/bin
export AS_INSTALL_PATH := C:/Program\ Files/BR/AS411
export WIN32_AS_PATH := "C:\Program Files\BR\AS411"
export WIN32_AS_BIN_PATH := "C:\Program Files\BR\AS411\bin-en"
export WIN32_AS_PROJECT_PATH := "C:\AS projects\Heater"
export WIN32_AS_SYSTEM_PATH := "C:\Program Files\BR\AS\System"
export WIN32_AS_VC_PATH := "C:\Program Files\BR\AS411\AS\VC"
export WIN32_AS_TEMP_PATH := "C:\AS projects\Heater\Temp"
export WIN32_AS_BINARIES_PATH := "C:\AS projects\Heater\Binaries"
export WIN32_AS_GNU_INST_PATH := "C:\Program Files\BR\AS411\AS\GnuInst\V4.1.2"
export WIN32_AS_GNU_BIN_PATH := "$(WIN32_AS_GNU_INST_PATH)\\bin" 
export WIN32_AS_INSTALL_PATH := "C:\Program Files\BR\AS411"

.suffixes:

ProjectMakeFile:

	@'$(AS_BIN_PATH)/4.9/BR.AS.AnalyseProject.exe' '$(AS_PROJECT_PATH)/WaterHeater.apj' -t '$(AS_TEMP_PATH)' -c '$(AS_CONFIGURATION)' -o '$(AS_BINARIES_PATH)'   -sfas -buildMode 'BuildAndTransfer'   

