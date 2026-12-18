# Zephyr RTOS

## Why Zephyr?

- Bare metal is like an empty plot: You pour the foundation, lay every brick, install every wire.
- FreeRTOS provides walls and floors: Scheduler and primitives are ready. Drivers, middleware, and system setup are still mostly your job.
- Zephyr is like a fully built, modern house: Many major systems are already in place. You mainly configure, connect, and customize for your application.

![images](images/why_zephyr.png)

## Zephyr Workspace and Toolchain setup [For Ubuntu] 

- Go to [Zephy Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html)

- Update and Upgrade the system 
```
sudo apt update
sudo apt upgrade
```

- Install Dependencies and verify
```
sudo apt install --no-install-recommends git cmake ninja-build gperf \
  ccache dfu-util device-tree-compiler wget python3-dev python3-venv python3-tk \
  xz-utils file make gcc gcc-multilib g++-multilib libsdl2-dev libmagic1
```
```
cmake --version
python3 --version
dtc --version
```

- Create Virtual environment
```
python3 -m venv ~/zephyrproject/.venv
```

- Activate the virtual environment
```
source ~/zephyrproject/.venv/bin/activate
```

- Install west 
```
pip install west
```

- Install Zephyr 
```
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0-rc1 zephyrproject
```

- Fetch various modules, the following command should be run outside the zephyr/ folder.
```
west update
```

- Export Zephyr for IDE's 
```
west zephyr-export
```

- Install Requirements for each Module 
```
west packages pip --install
```

- Install SDK Toolchain
```
west sdk install -t arm-zephyr-eabi

west sdk install -t x86_64-zephyr-elf
```

- Build and run hello-world application on QEMU.
```
# First check if 'led0' alias is present in your board's .dts file.
# Present in zephyr/boards/st/

west build -p always -b stm32f4_disco zephyr/samples/basic/blinky

# Now, if west flash does not work, run:
find ~ /opt -name "STM32_Programmer_CLI" 2>/dev/null # To find STM32CUBEIDE CLI path.

# add its bin directory to your shell's rc file.
export PATH="$PATH:/path/to/bin"

# Reload the shell
source ~/.zshrc 

# Then finally flash
west flash
```

## Application Development in Zephyr 

### Creating an Application in Zephyr 

- Two ways:
    1. Using a reference workspace application.
    2. Creating an application by hand.

### **Using a reference workspace application**

1. Clone the sample-application repo inside zephyrproject/ as any name of your choice
```
git clone https://github.com/zephyrproject-rtos/example-application.git my-apps
```

2. Go into my-apps/ and use the template to create your own app.
```
cp -r app my-app-1
```

- Zephyr uses CMake for its build system, so CMake looks for CMakelists.txt present in my-app-1/
- This is the entry point in the build process.

- VERSION File:
```
VERSION_MAJOR = 1   # big, breaking changes or milestones
VERSION_MINOR = 0   # new features that are backward compatible
PATCHLEVEL = 0      # bug fixes or small improvements
VERSION_TWEAK = 0   # often used for build iterations or packaging adjustments
EXTRAVERSION =      # A free text tag that gets appended to the numeric version (e.g. rc1, beta, dev, nightly)
```

- Kconfig - application level config file, entry point for adding app level configs and menus into zephyr's global config.

### **Creating an application by hand**

**Device Tree**

- A data format and language for describing hardware in a platform independent way.

- Devicetree describes what hardware exists and how it is wired so firmware and operating systems can configure devices without hardcoding board details.

- &node{...} means "reopen an alredy defined, labeled node and modify/extend it".

**Key Devicetree file types**

- DTS (Device Tree Source): The top level board file. You only create this when adding a brand new board. It gives a complete description of the board: CPU, memory, buses and peripherals.

- DTSI (Device Tree Source Include): Reusable fragments that are included by .dts or other .dtsi files. These usually contain SoC definitions (e.g, stm32f746.dtsi). They cannot be compiled alone and are meant for sharing common pieces across boards or variants.

- Overlay (something.overlay): a small patch file that overrides or adds to a base .dts. You use overlays to adjust an existing board description for your application or hardware add-on (for example, when you want to add and configure an external sensor or peripheral that is not already defined in the board's default DTS).

- **SoC DTSI files** describe the microcontroller itself: which peripherals exist on-chip (UARTs, timers, I2C, etc) and their memory addresses.

- **Board DTS files** are specific to each board. They include the SoC DTSI and then add the external components (LEDs, buttons, sensors, connectors) and choose which on-chip peripherals are enabled.

- A board DTS doesn't redefine peripherals. It reuses the nodes from the SoC DTSI and configures them for that board (pins, status, frequency, etc).

**Writing device tree for your board**

- The device tree is hierarchial.

- SoC .dtsi files describe on chip peripherals. A board .dts includes the SoC .dtsi, enables the needed peripherals, and wires external parts on that board.

- When you design a new board that is close to a reference board, you usually copy the reference board .dts and change only what differs, such as pin muxing, clocks, memory sizes, GPIOs, and attached chips.

- You do not write everything from scratch. You reuse SoC and common board includes and only edit the deltas.

- For project specific or add on hardware changes, prefer an application .overlay instead of editing the board .dts.

**Nodes of a Device Tree**

- A node is one element in the device tree.

- It can represent a concrete hardware block, a logical collection, or global metadata. Every node sits under the single root node slash (/) and can have properties and child nodes.

- About @unit-address:
    
    The rule from the **DeviceTree Specification** is:
    - If a node has a reg property -> its unit address must be present, and the value after @ must match the first cell of reg.
    - If a node does not have reg -> the @unit-address part is omitted.

**Properties**

- Properties describe characteristics of the node.

```dts
mydevice@0x40001000 {
    compatible = "fastbit,mydevice";    // string
    reg = <0x40001000 0x100>;           // array of integers 
    
    threshold = <42>;                   // single 32-bit integer 
    speeds = <9600 115200 1000000>;     // array of integers

    mode = "fast";                      // string property
    supported-modes = "fast", "slow";   // string list 
    
    mac-address = [00 11 22 33 44 55];  // byte array
    init-sequence = [DE AD BE EF 01];   // byte array

    enable-feature-x;                   // boolean, present = true
}
```

- **'reg'** property: tells where the controller lives in the SoC's memory map and how large this register block is.
    - Example for STM32F303CC I2C1 \
    reg = <0x40005400 0x400> -> <base addr of its registers in the SoC's memory map &emsp;&emsp; size of the memory region it occupies>

    - The reg property tells where a device is located in its parent's address space.

    - It encodes the base address and, if applicable, the size of the region the device occupies.

    - Its exact format (address only, or address + size) depends on the parent's #address-cells and #size-cells.

- **'compatible'** property.
    - Used for device <-> driver binding in zephyr.

    - The compatible property is a list of strings that tells zephyr which driver should be used for a device. zephyr matches these strings with drivers, and if one fits, it connects that driver to the device node.

    - That means, in zephyr, drivers also declare which compatible strings they support.

    ```dts
    compatible = "fsl,mpc8641", "ns16550";
                        ^           ^
                        |           |
                  most specific  fallback
    ```
    
    - How to select the 'compatible' strings ?
        - The compatible strings are not random text.
        - It follows the convention "vendor,device".
        - The vendor part must come from the official list of devicetree vendor prefixes in Zephyr.
        - The device part should describe your hardware block, e.g. i2c, mpu6050, uart etc.
        - Whenever you are writing or editing a node in a board .dts or an app .overlay, you should consult the binding document (YAML) for that device.

    - Binding Documents (bindings)
        - Can be found under zephyr/dts/bindings/
        - Defines the compatible string(s).
        - Describes the properties that the node supports.
        - Lets zephyr build system validate .dts files and generate macros for driver code.
        - For any sensors, their .yaml can be found in zephyr/dts/sensor/
        - Binding files define which properties are required and which are optional.
        - They act as the contract between the devicetree node and the driver.
        - Usually, the driver writer creates the YAML binding.
        - When creating a new driver, you must also add a new binding file.
        - When using an existing driver, the binding is already there, you just configure it in your .dts or overlay.
        
    - During build time, zephyr checks each device node's compatible string against the YAML bindings. If a driver declares support for that compatible (using DT_DRV_COMPAT), Zephyr generates the necessary macros and compiles that driver into the final binary.

- **'phandle'** property 

    - In Devicetree, a phandle is like a pointer in C. It provides a way for one node to reference another, just as a pointer refers to a structure in C.
    ```dts
    node_b: node-b {
        interrupt-controller;
    };

    node-a {
        interrupt-parent = <&node_b>;
    }
    ```
    - interrupt-parent is a property of type phandle, because it holds a single reference (&node_b).
    - This 'phandle' tells the system: "node-a uses node-b as its interrupt controller.
    - How is this phandle info actually useful for us application or driver developers? 
        - we rely on devicetree_generated.h, which provides macros. These macros describe the phandle relationships, and that's how we access and use them in our applications and drivers.

- **'phandles'** property 
    - phandles properties are lists of node references in devicetree, used to connect one device to others.
    - They are most often used for pin assignments, mode/state selection, clock or power parent lists, and similar relationships where no per-entry arguments are needed.

- **'phandle-array'** type 
    - A phandle-array property is used whenever a consumer device needs to:
        - Reference another node (the provider/owner of a resource) and
        - Provide extra metadata (argument cells) that describe how it uses that resource.

        ```dts
        gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;            // &gpioa - phandle to gpioa node. Args: pin number and flags

        pwms = <&pwm15 0 100000 PWM_POLARITY_NORMAL>;   // &pwm15 - phandle to pwm15 node. Args: channel index, period, polarity 
        ```
    - Values that follow the phandle are called specifiers.
    - Interrupts in devicetree are described with a phandle-array.
    - One of the most common use of a phandle array type is to describe a consumers interrupt wiring to its driver by referencing the provider and adding specific cells such as pin or line number and trigger flags, so the driver can configure the provider correctly.

    **Specifier space**
    - Why do we describe a GPIO pin like this? Who decides this format?
    ```dts
    int-gpios = <&gpioa 0 GPIO_ACTIVE_HIGH>;
    ```
    - Above is a specifier space of 2 cells.
    ```dts
    some-phandle-array-prop = <&foo 1 2>, <&bar 3>; // Specifier space of 2 cells and specifier space of 1 cell.
    ```
    - A specifier space defines how many argument cells follow a phandle in a phandle-array property and what those cells mean.
    - It's defined by the provider node through a property like #gpio-cells, #pwm-cells, #clock-cells, etc.


## Custom board porting and bring up

![Diagram](images/LED_Blinking.png)

- Two ways to drive LEDs in Zephyr 
    1. Using the Zephyr binding + built-in LED driver
        - You describe LEDs in devicetree under a node with compatible = "gpio-leds".
        - The Zephyr LED driver (led_gpio.c) automatically binds to this node.
        - Your application then uses the LED API (led_on(), led_off()) from led.h.
        - Advantage: portable, abstract, no direct GPIO handling needed.

    2. Using your own driver / direct GPIO API 
        - You skip the gpio-leds binding and just configure the GPIO pin directly.
        - Your devicetree only describes the GPIO controller and pins.
        - The application uses the GPIO API (gpio_pin_set_dt(), etc) from gpio.h.
        - Advantage: custom behaviour, but less portable and less "Zephyr-idiomatic".

### Zephyr 'board' directory structure 

- When contributing to Zephyr, a <VENDOR> subdirectory is mandatory inside the boards/folder.
- For local repositories, any folder structure under <your-repo>/boards is acceptable.
- If your vendor exists in dts/bindings/vendor-prefixes.txt, you must use that vendor prefix as <VENDOR>. Otherwise you may keep your board directory inside boards/others.
- The directory name does not have to match the board name, and multiple boards can be defined in a single directory.

**board.yaml** file 
1. board.yaml is the high level metadata for a board. It tells Zephyr the board name, vendor, supported SoC's and variants, and any revisions.
2. board.yaml is **mandatory** in the board directory and provides the metadata west indexes.
3. The board name you use with west build -b <name> is the name defined in board.yaml.

**Kconfig.\<board>**
- The base software configuration for selecting SoC and other board and SoC related settings. This file is mandatory.
- <board> is exactly the board name defined in your board.yml and shown by west boards.
- Example: if board.yml says name: nimai_stm32f407vgt6_disc1, the file should be Kconfig.nimai_stm32f407vgt6_disc1

**\<board>_defconfig**
- Sets minimal, safe defaults so the board compiles and runs immediately. Enable only what is needed for basic bring up, such as the console and a default UART.
- The application developer can override board defaults in prj.conf
- During a build you can also adjust settings in menuconfig, if you want those changes to persist, save them back into prj.conf
    
    - **CONFIG_GPIO = y**
    - It builds the hardware agnostic GPIO subsystem and API. After it is enabled, your code can call functions like gpio_pin_configure and gpio_pin_set.

    Note 
    - Enabling CONFIG_GPIO alone will not help you to control MCU's gpios. You also need.
        1. The SoC specific GPIO driver selected by the SoC Kconfig, for example an STM32 GPIO driver.
        2. GPIO controller nodes in Devicetree with status = "okay" so device instances are created.

    Keep this in \<board>_defconfig because:
        1. Almost all applications require GPIO functionality.
        2. We don't know what is the status of this config item in Kconfig tree.
        3. It does not harm even if it is enabled elsewhere.

### Zephyr Build Process 

![Diagram](images/build_process.png)

**How Linux consumes Devicetree?**

Typical Flow:
Bootloader -> loads kernel image + .dtb -> kernel initializes drivers using the .dtb 

- A .dtb file is a Device Tree Blob, a binary encoding of the hardware description from .dts and .dtsi sources.
- It is produced by the Device Tree Compiler (DTC).

**How Zephyr consumes Devicetree?**

Zephyr does not generate or use a .dtb (Device Tree Blob) like linux does.

Zephyr's flow:
.dts -> preprocessed/analyzed -> direct C code generation

Instead of generating a .dtb, it uses -E (preprocessor) and custom scripts to:
- Generate zephyr.dts -> a preprocessed text version of the full tree.
- Generate edt.pickle -> a Python object used in build analysis.
- Generate devicetree_generated.h -> a C header file containing all devicetree data as C macros/constants (used by drivers and applications).

**/chosen node**

- The /chosen node acts as a global metadata node for the firmware or os. It holds global configuration information that the firmware needs at startup.
- It maps logical roles (like "main RAM", "system flash", "console device", or "boot source") to physical hardware nodes.
- Ensures global consistency across boards and vendors by offering a standardized mechanism to expose key firmware metadata, including memory configuration, base addresses, console interfaces, and boot locations.

```dts
/ {
    chosen {
        zephyr,flash = &flash0;                     // main program flash
        zephyr,sram = &sram0;                       // main system ram
        zephyr,console = &usart2;                   // system console UART
        zephyr,code-partition = &slot0_partition;   // image partition
    };
};
``` 
- **property name**: It is defined by Zephyr's DTS binding for the /chosen node (not by hardware vendor).
- **&flash0**: this is the property value, a phandle (pointer or reference) to another node elsewhere in you DTS that represents the actual flash device.

## Zephyr Application 001: LED Blinky on a custom board.

- Goal of this application is to build and run a minimal Zephyr program that toggles an on board LED using the GPIO subsystem.

- What it does 
    - Starts with LED off 
    - Toggles the LED off and on in a loop.
    - Uses a default period of 500 ms
    - Prints a simple status message to the console while running.

### gpio_is_ready_dt()

- gpio_is_ready_dt() is a GPIO subsystem convenience wrapper around device model API device_is_ready().
- It does runtime check that the GPIO controller device referenced by your devicetree spec exits and is usable.
- It confirms the device model ran the driver initialization for that GPIO port and that initialization returned success.
- For STM32 GPIO, it typically means the port level bring up completed, including enabling the peripheral clock and any required power domain setup.

### How Zephyr turns devicetree nodes into usable device instances

- Each enabled devicetree node that corresponds to a physical device and is supported by a driver results in a struct device instance being defined as a static object at build time and initialized during boot (system startup sequence that runs after reset and before your application main()).

- That struct device object is stored as a static object (not dynamically allocated by you).

- During boot, Zephyr runs each device's init function and updates dev->state->initialized and dev->state->init_res.

- When your application uses devicetree based macros, it gets a pointer to an existing struct device instance that was created during the build and initialized before main().

- For example, STM32 often has seperate controllers like GPIOA, GPIOB, GPIOC. Each enabled controller is a seperate **struct device** instance.

### Why prefer application overlays over editing the board DTS 

- If you edit the board dts and add application specific custom properties or wrapper compatibilities, every application that uses the board must also carry the matching custom binding, otherwise their builds will break.

- Using an application overlay keep the base board DTS generic and reusable, and the customization stays only with the application that needs it.

### Devicetree Overlay 

- A devicetree overlay is an application level DTS fragment that is merged with the board devicetree during the build, letting you add or override nodes and properties without modifying the board DTS. It helps you keep board files generic and reusable while each application can apply its own hardware configuration tweaks and custom properties safely.

**Creating devicetree overlays in Zephyr**

1. In your application root, create a folder named boards.
2. Create an overlay file named exactly like your dts for example \
    boards/nimai_stm32f407vgt6_disc1_stm32f407xx.overlay
3. Put your devicetree changes inside that file and build normally.
4. If you do not set CMake variable DTC_OVERLAY_FILE, Zephyr will automatically pick up boards/\<BOARD>.overlay if it exists

