#include <fstream>
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <string>


using namespace std; // no me encanta usarlo,
// porque aprendi que en proyectos largos no conviene, 
//pero aca no hay problema (igual, programo en ingles por convencion, para que se me quede el hábito)
mutex mtx;

void write_line(const std::string& file, int thread_id){
    lock_guard<mutex> lock(mtx);
    ofstream out(file, ios::app);
    out << "Hello Iram from thread n" + to_string(thread_id) + "\n";
}

int main(){
    const string route = "threads.txt";
    ofstream clear(route, ios::trunc);
    clear.close();

    vector<thread> threads;
    threads.reserve(5);

    for(int i = 1; i <= 5; ++i){
        threads.emplace_back(write_line, route, i);
    }
    for(auto& t : threads) t.join();

    cout << "Done. Printed at: " << route <<"\n";
    return 0;
}