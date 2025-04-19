#pragma once

#include <deque>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "geo.h"

namespace catalogue{
struct Stop{
	std::string stop_name;
	Coordinates coordinates;
};

struct Bus{
	std::string bus_name;
	std::vector<const Stop*> stops;
	std::unordered_set<const Stop*> unique_stops;
};

class TransportCatalogue {
	public:
	
	void AddStop(std::string_view stop_name, const Coordinates& coordinates);
	const Stop* FindStop(std::string_view stop_name)const;
	
	void AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops);
	const Bus* FindBus(std::string_view bus_name)const;
	
	double GetBusDistance(const Bus* bus)const;
	
	std::set<std::string_view> GetBusesOfStop(const Stop* stop)const;
	
	private:
	
	void FillStopnameToBus(const Bus* bus);
	
	std::deque<Stop> all_stops_;
	std::unordered_map<std::string_view, const Stop*, std::hash<std::string_view> > stopname_to_stop_;
	
	std::deque<Bus> all_buses_;
	std::unordered_map<std::string_view, const Bus*, std::hash<std::string_view> > busname_to_bus_;

	std::unordered_map<const Stop*, std::set<std::string_view>> stop_to_busname_;
};
}