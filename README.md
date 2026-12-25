# \# camera-gimbal

# 

# A from-scratch three-axis camera gimbal. First piece: roll and pitch estimation

# on an ESP32-S3 with an MPU-6050.

# 

# \## Wiring

# 

# | MPU-6050 (GY-521) | ESP32-S3 |

# |---|---|

# | VCC | 3V3 |

# | GND | GND |

# | SDA | GPIO8 |

# | SCL | GPIO9 |

# 

# \## Build and flash

# 

# Plug the board's COM/UART port into the PC, then:

# 

# &#x20;   pio run -t upload

# &#x20;   pio device monitor

# 

# Keep the board still until it prints `Ready.`

# 

# \## Tests

# 

# The filter and sensor decoding have no hardware dependencies and run on the PC

# (needs `g++`):

# 

# &#x20;   pio test -e native

# 

# \## How it works

# 

# A complementary filter integrates the gyro and slowly corrects it with the

# accelerometer. The accelerometer is ignored when its magnitude is far from 1 g.

# 

# \## Status

# 

# \- \[x] Tilt angles verified on the board

# \- \[ ] One-axis motor rig

# \- \[ ] Pitch and roll gimbal

# \- \[ ] Yaw axis

# \- \[ ] Custom PCB

