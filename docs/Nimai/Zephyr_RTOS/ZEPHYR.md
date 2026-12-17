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

1. Create a custom board port by adding a new board folder, a DTS from scratch, an optional pin control include, a board YAML file, Kconfig files, and CMakeLists.

2. Enable required on chip peripherals in the DTS, add a led's node and an aliases section for led0 and the console UART, then build the new board target with west.

3. Write a minimal blinky that uses the GPIO subsystem. Configure the LED pin and toggle it every 500 milliseconds using gpio_pin_configure_dt and gpio_pin_toggle_dt.

4. Get device bindings from the devicetree using DEVICE_DT_GET or device_get_binding, and verify readiness with device_is_ready.

5. Inspect the merged devicetree with west build -t devicetree to confirm that the LED alias maps to the expected pin.

6. Keep the app portable by using devicetree aliases instead of hard coded pins.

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
