//
//  datafetchObject.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 25/04/26.
//

import Foundation
import FirebaseDatabase
import SwiftUI

// fetch the data and fill the model 
class DataFetchObject {
    private var ref: DatabaseReference?
    private var _ledsStatusModel: dataModel?
    private var completionHandler: ((dataModel)->Void)?
    // dependency injection
    init(ref: DatabaseReference) {
        self.ref = ref
        
    }
    public func getDatabaseValue() -> dataModel? {
        return _ledsStatusModel
    }
    
    public func startFetchingRealTimeDB() {
        fetchRealTimeData()
    }
    
}

extension DataFetchObject {
    func fetchCurrentRGBY_Status(_ completion: @escaping (dataModel)->Void) {
        let mainRef = ref?.child("/RAR/bulb")
        mainRef?.getData() { error, snapshot in
            print("RAR -->>  error \(error?.localizedDescription ?? "NA")  snapshot -\(snapshot?.description ?? "NA")")
            guard error == nil else {
                print(error!.localizedDescription)
                return
            }
            // Check if data exists
            if snapshot?.exists() == true {
                if let value = snapshot?.value as? [String: Any], let data = try? JSONSerialization.data(withJSONObject: value) {
                    if let ledsStatusModel = try?  JSONDecoder().decode(dataModel.self, from: data) {
                        self._ledsStatusModel = ledsStatusModel
                        self.completionHandler = completion
                        completion(ledsStatusModel)
                        self.fetchRealTimeData()
                    }
                }
            }
        }
    }
    
    func fetchRealTimeData() {
        let mainRef = ref?.child("/RAR/bulb")
        mainRef?.observe(.value) { snapshot in
            // Check if data exists
            if snapshot.exists() == true {
                if let value = snapshot.value as? [String: Any], let data = try? JSONSerialization.data(withJSONObject: value) {
                    if let ledsStatusModel = try?  JSONDecoder().decode(dataModel.self, from: data) {
                        self._ledsStatusModel = ledsStatusModel
                        self.completionHandler!(ledsStatusModel)
                    }
                }
            }

        }
    }
}
