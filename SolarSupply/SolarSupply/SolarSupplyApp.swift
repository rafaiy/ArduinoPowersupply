//
//  SolarSupplyApp.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 25/04/26.
//

import SwiftUI
import FirebaseCore


@main
struct SolarSupplyApp: App {
    
    init() {
        FirebaseApp.configure()
    }
    
    
    var body: some Scene {
        WindowGroup {
            ContentView()
        }
    }
}
