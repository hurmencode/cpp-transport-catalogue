#include "stat_reader.h"
#include <iostream>

void ParseAndPrintStat(const catalogue::TransportCatalogue& tansport_catalogue, std::string_view request,std::ostream& output) {
    std::string_view parsed_request = request.substr(0, request.find(' '));
    std::string_view request_data = request.substr(request.find(' ')+1,request.size());
                                                
    if(parsed_request == "Bus"){
        auto bus = tansport_catalogue.FindBus(request_data);
        if(bus==nullptr){
            output<< request <<": not found"<< std::endl;
        }else{
            output<< request <<": "<<bus->stops.size()
                                <<" stops on route, "<< bus->unique_stops.size()
                                <<" unique stops, " << tansport_catalogue.GetBusDistance(bus)
                                <<" route length"<<std::endl;
        }
    }
                        
    if(parsed_request == "Stop"){
        auto stop = tansport_catalogue.FindStop(request_data);
        if(stop==nullptr){
            output<< request <<": not found"<<std::endl;                    
        }else if(tansport_catalogue.GetBusesOfStop(stop).size()==0){
            output<< request <<": no buses"<<std::endl;                    
        }else{
            output<< request <<": buses ";
            for(const std::string_view bus: tansport_catalogue.GetBusesOfStop(stop)){
                output << bus <<" ";
            }
            output << std::endl;
        }
    }
}