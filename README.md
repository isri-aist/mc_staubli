# Staubli robot module for [mc_rtc](https://jrl-umi3218.github.io/mc_rtc/)

This package contains a software representation, or a robot module, of staubli tx2_60 and tx60 robot platform. This robot module is used by [mc_rtc](https://jrl-umi3218.github.io/mc_rtc/) framework to realize control of UR10 robot in simulation or in experiments with real platform.

## Required dependencies
- [mc_rtc](https://jrl-umi3218.github.io/mc_rtc/)
- [staubli_description](https://github.com/isri-aist/staubli_description)

## Build instructions

- Using [mc_rtc_superbuild](https://github.com/mc-rtc/mc-rtc-superbuild) 

  When using the recommanded installation of mc_rtc using mc-rtc-superbuild, you have the option to install all the dependencies at once. To perform this installation please follow the given instructions :

  > Please note that the path given below may change depending on your setup.

  ```bash
  cd ~/workspace/mc-rtc-superbuild/build
  cmake . -DWITH_STAUBLI=ON
  make
  ```

- From source 

  ```bash
  git clone https://github.com/isri-aist/mc_staubli
  cd mc_staubli
  mkdir build
  cd build
  cmake .. 
  make
  sudo make install
  ```
## Basic run 

In `~/.config/mc_rtc/mc_rtc.yaml` : 

```yaml
# General mc_rtc configuration to run a ur10 controller at 1kHz
MainRobot: staubli_tx2_60 # or staubli_tx60
Enabled: Posture
Timestep: 0.002
```

Then run the following commands in separate terminals : 

```bash
mc_rtc_ticker
ros2 launch mc_rtc_ticker display.launch
```