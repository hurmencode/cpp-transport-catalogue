#include "stat_reader.h"
#include <iostream>

void ParseAndPrintStat(const catalogue::TransportCatalogue& transport_catalogue, std::string_view request,std::ostream& output) {
    std::string_view parsed_request = request.substr(0, request.find(' '));
    std::string_view request_data = request.substr(request.find(' ')+1,request.size());
                                                
    if(parsed_request == "Bus"){
        auto bus = transport_catalogue.FindBus(request_data);
        auto inf = transport_catalogue.GetInfoRoute(request_data);
        if(bus==nullptr){
            output<< request <<": not found"<< std::endl;
        }else{
            output<< request <<": "<<inf->stops_on_route
                                <<" stops on route, "<< inf->unique_stops
                                <<" unique stops, " << inf->route_lengh
                                <<" route length, "<< inf->curv
                                << " curvature" <<std::endl;
        }
    }
                        
    if(parsed_request == "Stop"){
        auto stop = transport_catalogue.FindStop(request_data);
        if(stop == nullptr){
            output<< request <<": not found"<<std::endl;                    
        }else if(transport_catalogue.GetBusesOfStop(*stop).size()==0){
            output<< request <<": no buses"<<std::endl;                    
        }else{
            std::set<std::string_view> buses(transport_catalogue.GetBusesOfStop(*stop).begin(), transport_catalogue.GetBusesOfStop(*stop).end());
            output<< request <<": buses ";
            for(const std::string_view bus: buses){
                output << bus <<" ";
            }
            output << std::endl;
        }
    }
}