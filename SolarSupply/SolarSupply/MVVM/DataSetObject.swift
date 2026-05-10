//
//  DataSetObject.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 04/05/26.
//

import Foundation
import FirebaseDatabase
import SwiftUI

enum ValueType {
    case red(Bool)
    case green(Bool)
    case yellow(Bool)
    case blue(Bool)
}

class DataSetObject {
    private var ref: DatabaseReference?

    
    init(ref: DatabaseReference) {
        self.ref = ref
    }
}



extension DataSetObject {
    func setData(_ ValueType: ValueType) {
        let mainRef = ref?.child("/RAR/bulb")
        switch ValueType {
        case .red(let value):
            mainRef?.updateChildValues(["red": value])
        case .green(let value):
            mainRef?.updateChildValues(["green": value])
        case .yellow(let value):
            mainRef?.updateChildValues(["yellow": value])
        case .blue(let value):
            mainRef?.updateChildValues(["blue": value])
        }
    }
}
