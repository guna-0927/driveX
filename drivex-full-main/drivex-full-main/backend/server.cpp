#include <iostream>
#include <fstream>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <vector>
#include <cstdlib>
#include <sys/socket.h>

using namespace std;

// ===============================
// 🔍 EXTRACT JSON VALUE
// ===============================
string extract(string req, string key)
{
    int start = req.find("\"" + key + "\"");
    if (start == string::npos)
        return "";

    start = req.find(":", start);
    if (start == string::npos)
        return "";

    start += 2; // skip :"
    int end = req.find("\"", start);

    if (end == string::npos)
        return "";

    return req.substr(start, end - start);
}

// ===============================
int main()
{
    int port = getenv("PORT") ? atoi(getenv("PORT")) : 8080;

    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    char buffer[30000];

    // ===============================
    // 🔧 CREATE SOCKET
    // ===============================
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // ===============================
    // 🔧 BIND
    // ===============================
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (::bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        return 1;
    }

    // ===============================
    // 🔧 LISTEN
    // ===============================
    if (listen(server_fd, 5) < 0)
    {
        perror("Listen failed");
        return 1;
    }

    cout << "🚀 Backend running on port " << port << endl;

    // ===============================
    // 🔁 MAIN LOOP
    // ===============================
    while (true)
    {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);

        if (new_socket < 0)
        {
            perror("Accept failed");
            continue;
        }

        memset(buffer, 0, sizeof(buffer));
        int valread = read(new_socket, buffer, sizeof(buffer));

        if (valread <= 0)
        {
            close(new_socket);
            continue;
        }

        string request(buffer);
        string response;

        // ===============================
        // ✅ CORS
        // ===============================
        if (request.find("OPTIONS") != string::npos)
        {
            response =
                "HTTP/1.1 200 OK\r\n"
                "Access-Control-Allow-Origin: *\r\n"
                "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
                "Access-Control-Allow-Headers: Content-Type\r\n\r\n";
        }

        // ===============================
        // 🚗 CREATE BOOKING
        // ===============================
        else if (request.find("POST /book") != string::npos)
        {
            string vehicle = extract(request, "vehicle");
            string amount = extract(request, "amount");
            string method = extract(request, "method");
            string date = extract(request, "date");

            cout << "📥 New Booking: " << vehicle << endl;

            ofstream file("bookings.txt", ios::app);
            file << vehicle << "," << amount << "," << method << "," << date << "\n";
            file.close();

            response =
                "HTTP/1.1 200 OK\r\n"
                "Access-Control-Allow-Origin: *\r\n\r\nBooked";
        }

        // ===============================
        // 📜 GET BOOKINGS
        // ===============================
        else if (request.find("GET /bookings") != string::npos)
        {
            ifstream file("bookings.txt");

            string json = "[";
            string line;
            bool first = true;

            while (getline(file, line))
            {
                if (line.empty())
                    continue;

                vector<string> parts;
                string temp = "";

                for (char c : line)
                {
                    if (c == ',')
                    {
                        parts.push_back(temp);
                        temp = "";
                    }
                    else
                    {
                        temp += c;
                    }
                }
                parts.push_back(temp);

                // ✅ HANDLE BOTH 4 & 5 FIELDS
                if (parts.size() < 4)
                    continue;

                string date = parts[3];

                if (parts.size() >= 5)
                {
                    date += " " + parts[4]; // merge date + time
                }

                if (!first)
                    json += ",";
                first = false;

                json += "{";
                json += "\"vehicle\":\"" + parts[0] + "\",";
                json += "\"amount\":\"" + parts[1] + "\",";
                json += "\"method\":\"" + parts[2] + "\",";
                json += "\"date\":\"" + date + "\"";
                json += "}";
            }

            json += "]";

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n"
                "Access-Control-Allow-Origin: *\r\n\r\n" +
                json;
        }

        // ===============================
        // ❌ DELETE BOOKING
        // ===============================
        else if (request.find("POST /deleteOne") != string::npos)
        {
            string id = extract(request, "id");

            int index = atoi(id.c_str());

            ifstream file("bookings.txt");
            vector<string> lines;
            string line;

            while (getline(file, line))
                lines.push_back(line);
            file.close();

            if (index >= 0 && index < lines.size())
            {
                lines.erase(lines.begin() + index);

                ofstream out("bookings.txt");
                for (auto &l : lines)
                    out << l << endl;
                out.close();

                response =
                    "HTTP/1.1 200 OK\r\n"
                    "Access-Control-Allow-Origin: *\r\n\r\nDeleted";
            }
            else
            {
                response =
                    "HTTP/1.1 400 Bad Request\r\n"
                    "Access-Control-Allow-Origin: *\r\n\r\nInvalid Index";
            }
        }

        // ===============================
        // 🏠 REGISTER HOST
        // ===============================
        else if (request.find("POST /registerHost") != string::npos)
        {
            string name = extract(request, "name");
            string phone = extract(request, "phone");
            string car = extract(request, "car");
            string number = extract(request, "number");

            ofstream file("hosts.txt", ios::app);
            file << name << "," << phone << "," << car << "," << number << "\n";
            file.close();

            response =
                "HTTP/1.1 200 OK\r\n"
                "Access-Control-Allow-Origin: *\r\n\r\nHost Added";
        }

        // ===============================
        // 📜 GET HOSTS
        // ===============================
        else if (request.find("GET /hosts") != string::npos)
        {
            ifstream file("hosts.txt");

            string json = "[";
            string line;
            bool first = true;

            while (getline(file, line))
            {
                if (line.empty())
                    continue;

                vector<string> parts;
                string temp = "";

                for (char c : line)
                {
                    if (c == ',')
                    {
                        parts.push_back(temp);
                        temp = "";
                    }
                    else
                    {
                        temp += c;
                    }
                }
                parts.push_back(temp);

                if (parts.size() < 4)
                    continue;

                if (!first)
                    json += ",";
                first = false;

                json += "{";
                json += "\"name\":\"" + parts[0] + "\",";
                json += "\"phone\":\"" + parts[1] + "\",";
                json += "\"car\":\"" + parts[2] + "\",";
                json += "\"number\":\"" + parts[3] + "\"";
                json += "}";
            }

            json += "]";

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n"
                "Access-Control-Allow-Origin: *\r\n\r\n" +
                json;
        }

        // ===============================
        // DEFAULT
        // ===============================
        else
        {
            response =
                "HTTP/1.1 200 OK\r\n"
                "Access-Control-Allow-Origin: *\r\n\r\nDriveX API Running";
        }

        send(new_socket, response.c_str(), response.size(), 0);
        close(new_socket);
    }

    return 0;
}