//
//  ContentView.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 25/04/26.
//

import SwiftUI

struct ContentView: View {

    @StateObject var sharedObject = ArduinoControlModel.shared

    
    var body: some View {
        VStack {
            
            if let _sharedObject = sharedObject._ledsStatusModel {
                HStack {
                    Toggle(isOn: Binding(get: {
                        _sharedObject.green
                    }, set: { newValue in
                        // do nothing for now
                        sharedObject.updateData(valueType: .green(newValue))
                    })) {
                        Text("Green: ")

                    }
                    .tint(Color.green)
                }
                
                
                HStack {
                    Toggle(isOn: Binding(get: {
                        _sharedObject.blue
                    }, set: { newValue in
                        // do nothing for now
                        sharedObject.updateData(valueType: .blue(newValue))

                    })) {
                        Text("blue: ")

                    }
                    .tint(Color.blue)
                }
                
                
                HStack {
                    Toggle(isOn: Binding(get: {
                        _sharedObject.yellow
                    }, set: { newValue in
                        // do nothing for now
                        sharedObject.updateData(valueType: .yellow(newValue))

                    })) {
                        Text("Yellow: ")

                    }
                    .tint(Color.yellow)
                }
                
                HStack {
                    Toggle(isOn: Binding(get: {
                        _sharedObject.red
                    }, set: { newValue in
                        // do nothing for now
                        sharedObject.updateData(valueType: .red(newValue))
                    })) {
                        Text("Red: ")
                    }
                    .tint(Color.red)
                }
            }
        }.onAppear(perform: {
            ArduinoControlModel.shared.fetchData()
        })
        .padding()
    }
}

#Preview {
    ContentView()
}
