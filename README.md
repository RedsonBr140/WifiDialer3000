# 📞 WiFiDialer3000

WiFiDialer3000 is an ESP32-based experimental modem emulator that bridges UART-based “dial-up style” communication to a modern Wi-Fi + PPP + NAT stack.

It simulates a classic AT-command modem interface while routing data through PPPoS over UART and sharing internet via Wi-Fi NAT.

---

## ⚙️ Current Architecture (WIP)
UART (AT + DATA)
↓
AT Parser (basic command handling)
↓
Mode Switch (COMMAND / DATA)
↓
PPPoS (lwIP PPP stack over UART)
↓
lwIP IP stack
↓
NAT (ip_napt)
↓
Wi-Fi STA interface (internet uplink)

> :warning: Expect instability — this is a **networking lab disguised as a modem**.

## 📞 Status

> 🟡 Experimental / unstable  
> 🟡 Performance tuning in progress  
> 🟢 Functional PPP + NAT bridge exists  
> 🔴 Not production ready