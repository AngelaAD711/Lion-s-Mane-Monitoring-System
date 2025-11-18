# 🍄 Lion’s Mane Monitoring System
A fully automated environment-monitoring system for growing **Hericium erinaceus**  
(Lion’s Mane mushroom), based on the research of Paul Stamets.

The system measures:

- 🌡️ Temperature  
- 💧 Humidity  
- 💡 Light (lux)  
- 📦 Growth stage conditions  
- 🔔 Alerts using LEDs, LCD, and buzzer  
- 👆 Manual stage switching with a button

This repository provides complete Arduino code and documentation for building
a real Lions Mane environmental controller.

---

## 🔧 Hardware Used

- Arduino Uno / Nano  
- DHT11 or DHT22 (temperature + humidity)  
- Photoresistor (LDR) with 10k resistor  
- 16×2 LCD display  
- Red, Yellow, Green LEDs  
- Piezo Buzzer  
- Pushbutton (stage switching)  
- Wiring (see `/docs/wiring_diagram.png` if added)

---

## 🍄 Lion’s Mane Growth Stages (according to Paul Stamets)

### **1. Colonization**
- Temperature: 21–24 °C  
- Light: 0 lux (dark)  
- Humidity: irrelevant (bag closed)  
- CO₂: high (no fresh air)

### **2. Primordia Formation (pins forming)**
- **Most sensitive stage**
- Temperature: 13–16 °C  
- Humidity: 95–100%  
- Light: 200–500 lux  
- CO₂: < 800 ppm

### **3. Fruiting**
- Temperature: 16–21 °C  
- Humidity: 85–95%  
- Light: 500–1,000 lux  
- CO₂: < 600 ppm

All these conditions are enforced and checked automatically by the system.

---

## ▶️ How to Use

1. Upload the code in `/src/lions_mane_monitoring.ino`
2. Press the button to cycle through stages:
   - 1 → Colonization  
   - 2 → Primordia  
   - 3 → Fruiting  
3. LCD shows the current status (temp/humidity/lux)
4. LEDs + buzzer warn when conditions are **too high** or **too low**

---

## 📈 Planned Future Expansions
- SD-card data logging  
- CO₂ sensor integration (MH-Z19)  
- Wi-Fi dashboard (ESP32)  
- Automatic humidity & fan controls  
- Smartphone app interface  
- 3D-printed case files  

---

## 📜 License
MIT License — free for personal and commercial use.
