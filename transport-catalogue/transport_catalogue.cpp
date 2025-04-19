#include "transport_catalogue.h"
#include <algorithm>

namespace catalogue{
void TransportCatalogue::AddStop(std::string_view stop_name, const Coordinates& coordinates){
    Stop temp_stop;
    temp_stop.stop_name = stop_name;
    temp_stop.coordinates = coordinates;
    all_stops_.push_back(std::move(temp_stop));

    stopname_to_stop_.insert({all_stops_.back().stop_name, &all_stops_.back()});
    stop_to_busname_[&all_stops_.back()]={};
}

const Stop* TransportCatalogue::FindStop(std::string_view stop_name)const{
    if(stopname_to_stop_.count(stop_name) != 0){
        return stopname_to_stop_.at(stop_name);
    }
    return nullptr;
}

void TransportCatalogue::FillStopnameToBus(const Bus* bus){
    for(const Stop* stop: bus->stops){
        stop_to_busname_[stop].insert(bus->bus_name);
    }
}

void TransportCatalogue::AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops){
    Bus temp_bus;
    temp_bus.bus_name = bus_name;
    for(const std::string_view& stop : stops){
        temp_bus.stops.push_back(stopname_to_stop_.at(stop));
        temp_bus.unique_stops.insert(stopname_to_stop_.at(stop));
    }

    all_buses_.push_back(std::move(temp_bus));
    busname_to_bus_.insert({all_buses_.back().bus_name,&all_buses_.back()});

    FillStopnameToBus(&all_buses_.back());
}

const Bus* TransportCatalogue::FindBus(std::string_view bus_name)const{
    if(busname_to_bus_.count(bus_name) != 0){
        return busname_to_bus_.at(bus_name);
    }
    return nullptr;
}

double TransportCatalogue::GetBusDistance(const Bus* bus)const{
    double result = 0.;
    for(int i = 0; i< (bus->stops.size())-1; ++i){
        result += ComputeDistance(bus->stops[i]->coordinates, bus->stops[i+1]->coordinates);
    }
    return result;
}

std::set<std::string_view> TransportCatalogue::GetBusesOfStop(const Stop* stop)const{
    return stop_to_busname_.at(stop);
}
}