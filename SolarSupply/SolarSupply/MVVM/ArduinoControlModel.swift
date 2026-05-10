//
//  viewModel.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 25/04/26.
//
import Firebase
import FirebaseDatabase
import SwiftUI

class ArduinoControlModel : ObservableObject{
    var ref: DatabaseReference?
    static var shared = ArduinoControlModel()
    private var dataObj: DataFetchObject?
    private var dataSetObj: DataSetObject?
    @Published var _ledsStatusModel: dataModel?
    
    init() {
        ref = Database.database().reference()
    }
    
}




extension ArduinoControlModel {
    func fetchData() {
        if let ref = ref {
            print("Fetching data...")
            dataObj = DataFetchObject(ref: ref)
            dataObj?.fetchCurrentRGBY_Status { datamodel in
                self._ledsStatusModel = datamodel
            }
        }
    }
    
    func updateData(valueType: ValueType) {
        if let ref = ref {
            print("Updating data...")
            dataSetObj = DataSetObject(ref: ref)
            dataSetObj?.setData(valueType)
        }
    }
    
}

