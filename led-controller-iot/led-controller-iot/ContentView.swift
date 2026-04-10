//
//  ContentView.swift
//  led-controller-iot
//
//  Created by Jair Orlando Huaman Bellido on 8/04/26.
//

import SwiftUI
import Foundation
import CocoaMQTT
struct ContentView: View {
    
    @State private var isLedOn = false
    @StateObject private var mqttManager = MQTTManager(host: "127.0.0.1", port: 1883)
    var body: some View {
        VStack {
            HStack {
                Text("Off")
                Toggle("",isOn: $isLedOn)
                    .toggleStyle(.switch)
                    .onChange(of: isLedOn) { oldValue,value in
                        
                        let topic = value ?  "led/on" : "led/off"
                        let payload = value ? "ON" : "OFF"
                        self.mqttManager.publish(topic: topic, message: payload)
                    
                    }
                Text("On")
            }
        
        }
        .frame(width: 200, height: 300, alignment: .center)
        .padding()
        .cornerRadius(15)
        .onAppear() {
            self.mqttManager.connect()
        }
    }
    
}

#Preview {
    ContentView().frame(minWidth: 600, minHeight: 700)
}

