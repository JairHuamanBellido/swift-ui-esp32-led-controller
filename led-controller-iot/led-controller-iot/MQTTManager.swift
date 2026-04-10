import Foundation
import CocoaMQTT
import Combine

class MQTTManager: ObservableObject {
    
    // MARK: - Published State
    @Published var isConnected: Bool = false
    @Published var lastMessage: String = ""
    
    // MARK: - Private
    private var mqtt: CocoaMQTT?
    
    // MARK: - Configuration
    private let clientID: String
    private let host: String
    private let port: UInt16
    
    // MARK: - Init
    init(host: String, port: UInt16 = 1883, clientID: String = "ios-client-\(UUID().uuidString.prefix(8))") {
        self.host = host
        self.port = port
        self.clientID = clientID
    }
    
    // MARK: - Connect
    func connect(username: String? = nil, password: String? = nil) {
        let mqtt = CocoaMQTT(clientID: clientID, host: host, port: port)
        mqtt.username = username
        mqtt.password = password
        mqtt.keepAlive = 60
        mqtt.autoReconnect = true
        mqtt.delegate = self
        self.mqtt = mqtt
        _ = mqtt.connect()
    }
    
    // MARK: - Disconnect
    func disconnect() {
        mqtt?.disconnect()
    }
    
    // MARK: - Publish
    func publish(topic: String, message: String, qos: CocoaMQTTQoS = .qos1, retained: Bool = false) {
        guard isConnected else {
            print("[MQTTManager] Cannot publish — not connected.")
            return
        }
        mqtt?.publish(topic, withString: message, qos: qos, retained: retained)
        print("[MQTTManager] Published to '\(topic)': \(message)")
    }
    
    // MARK: - Subscribe
    func subscribe(topic: String, qos: CocoaMQTTQoS = .qos1) {
        mqtt?.subscribe(topic, qos: qos)
    }
    
    // MARK: - Unsubscribe
    func unsubscribe(topic: String) {
        mqtt?.unsubscribe(topic)
    }
}

// MARK: - CocoaMQTTDelegate
extension MQTTManager: CocoaMQTTDelegate {
    
     
    func mqtt(_ mqtt: CocoaMQTT, didConnectAck ack: CocoaMQTTConnAck) {
        if ack == .accept {
            DispatchQueue.main.async {
                self.isConnected = true
            }
            print("[MQTTManager] Connected to \(host):\(port)")
        } else {
            print("[MQTTManager] Connection refused — ack: \(ack)")
        }
    }
    
    func mqttDidDisconnect(_ mqtt: CocoaMQTT, withError err: Error?) {
        DispatchQueue.main.async {
            self.isConnected = false
        }
        if let err = err {
            print("[MQTTManager] Disconnected with error: \(err.localizedDescription)")
        } else {
            print("[MQTTManager] Disconnected.")
        }
    }
    
    func mqtt(_ mqtt: CocoaMQTT, didReceiveMessage message: CocoaMQTTMessage, id: UInt16) {
        let payload = message.string ?? ""
        DispatchQueue.main.async {
            self.lastMessage = payload
        }
        print("[MQTTManager] Received on '\(message.topic)': \(payload)")
    }
    
    func mqtt(_ mqtt: CocoaMQTT, didPublishMessage message: CocoaMQTTMessage, id: UInt16) {
        print("[MQTTManager] Message published — id: \(id)")
    }
    
    func mqtt(_ mqtt: CocoaMQTT, didPublishAck id: UInt16) {
        print("[MQTTManager] Publish acknowledged — id: \(id)")
    }
    
    func mqtt(_ mqtt: CocoaMQTT, didSubscribeTopics success: NSDictionary, failed: [String]) {
        print("[MQTTManager] Subscribed: \(success.allKeys), failed: \(failed)")
    }
    
    func mqtt(_ mqtt: CocoaMQTT, didUnsubscribeTopics topics: [String]) {
        print("[MQTTManager] Unsubscribed: \(topics)")
    }
    
    func mqttDidPing(_ mqtt: CocoaMQTT) {
        print("[MQTTManager] Ping sent.")
    }
    
    func mqttDidReceivePong(_ mqtt: CocoaMQTT) {
        print("[MQTTManager] Pong received.")
    }
}
