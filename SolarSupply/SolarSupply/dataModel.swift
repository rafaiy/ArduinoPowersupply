//
//  dataModel.swift
//  SolarSupply
//
//  Created by Rafaiy Rahman on 25/04/26.
//

import Foundation

struct dataModel: Codable {
    var red:Bool
    var green:Bool
    var blue:Bool
    var yellow:Bool
    
    init(from decoder: any Decoder) throws {
        let container = try decoder.container(keyedBy: CodingKeys.self)
        self.red = try container.decode(Bool.self, forKey: .red)
        self.green = try container.decode(Bool.self, forKey: .green)
        self.blue = try container.decode(Bool.self, forKey: .blue)
        self.yellow = try container.decode(Bool.self, forKey: .yellow)
    }
}
