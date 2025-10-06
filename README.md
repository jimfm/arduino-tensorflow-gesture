# Gesture Detection Glove with TensorFlow Lite

A machine learning-powered gesture recognition system for Arduino using TensorFlow Lite. This project replaces manual threshold tuning with a trained neural network for more accurate and robust hand gesture detection.

## Project Goal

Traditional gesture detection relies on manually tuned thresholds for each sensor, which is time-consuming and limited in accuracy. This project uses TensorFlow Lite for Microcontrollers to deploy a neural network trained on gesture data, enabling:

- **Higher accuracy**: ML models learn complex patterns between finger positions and gestures
- **Adaptability**: The model generalizes better to variations in hand size and sensor placement
- **Scalability**: Easy to add new gestures by collecting training data rather than tuning thresholds
- **Context awareness**: The network can learn gesture sequences and temporal patterns

The system collects sensor readings from bend sensors and a thumb switch, feeds them through a TensorFlow Lite model running on-device, and classifies gestures in real-time.

## Hardware Requirements

- **Arduino Nano RP2040 Connect**
- **3x Bend/Flex Sensors** (measuring finger flexion)
- **1x Thumb-activated Switch** (binary input for thumb state)
- Pull-down resistors for analog sensors (typically 10kΩ)
- Power supply (USB or battery)

## Software Requirements

- Arduino IDE 2.x or later
- TensorFlow Lite for Microcontrollers library
- Arduino_LSM6DSOX library (if using IMU data)
- Python 3.x with TensorFlow/Keras (for model training)

## Workflow

1. **Data Collection**: Record sensor readings for different gestures
2. **Model Training**: Train a neural network using TensorFlow/Keras in Python
3. **Model Conversion**: Convert the model to TensorFlow Lite format
4. **Deployment**: Load the TFLite model onto the Arduino
5. **Inference**: Run real-time gesture classification on-device

## Installation

1. Clone this repository
2. Install required Arduino libraries via Library Manager:
   - TensorFlow Lite for Microcontrollers
3. Set up Python environment for model training:
   ```bash
   pip install tensorflow numpy pandas scikit-learn
   ```
4. Open the sketch in Arduino IDE
5. Upload to your Arduino Nano RP2040 Connect

## Usage

(To be added: instructions for data collection, training, and deployment)

## License

MIT
