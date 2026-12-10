#include "include/Server.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace nlohmann::literals;

Server::Server(std::string addr, int port) 
    : _address { addr }
    , _port { port }
{ setup_endpoints(); }

Server::Server() 
    : _address { default_address }
    , _port { default_port }
{ setup_endpoints(); }

std::string Server::address() const { return _address; }
int Server::port() const { return _port; }

void Server::listen() {
    bool status { __svr.listen(default_address, 8080) };

    if (status) std::cout << "Dandy";
    else std::cout << "Not Dandy";
}


bool Server::valid_ipv4(std::string_view addr){
    return false;
}

void Server::setup_endpoints() {

    __svr.Get(landing_page_url, [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("Hello, World!", "text/plain");
    });


    /*
        General API Endpoints for iPod
    */
   
    __svr.Post(ipod_url, [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("General API", "text/plain");
    });

    __svr.Post(ipod_url + "/state", [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("State of ipod (404 if no ipod loaded, and 200 is loaded)", "text/plain");
    });


    /*
        API Endpoints for playlist(s)
    */

    __svr.Get(ipod_url + "/playlists", [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("Get JSON of playlists on ipod loaded, 404 if no ipod loaded", "text/plain");
    });

    __svr.Get(ipod_url + "/playlist", [this](const httplib::Request &req, httplib::Response &res) {
        guint32 track_id = req.get_param_value("id");
        res.set_content("Get JSON of playlist on ipod loaded, 404 if no ipod loaded or no playlist", "text/plain");
    });


    /*
        API Endpoints for track(s)
    */

    __svr.Get(ipod_url + "/tracks", [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("Get JSON of tracks on ipod loaded, 404 if no ipod loaded", "text/plain");
    });

    __svr.Get(ipod_url + "/tracks", [this](const httplib::Request &req, httplib::Response &res) {
        res.set_content("Get JSON of tracks on ipod loaded, 404 if no ipod loaded", "text/plain");
    });




}