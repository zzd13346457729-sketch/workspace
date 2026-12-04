#include <iostream>
#include <string>
#include<vector>
#include<fstream>
#include<sstream>
struct Record{
    std::string subject;
    int minutes;
};
bool add_record(
    std::vector<Record>& records,
    const std::string& subject,
    int minutes
);
std::vector<Record> load_records
(const std::string& filename){
    std::vector<Record> records;
    std::ifstream f(filename);
    if(!f){
        std::cout<<"Can not open file.\n";
        return records;
    }
    std::string line;
    int line_number = 0;
    while(std::getline(f,line)){
        Record r{"", 0};
        line_number+=1;
        std::istringstream row(line);
        if(!(row>>r.subject>>r.minutes)){
            std::cout<<"Invalid format at line "<<line_number<<": "<<line<<"\n";
            continue;
        }else{
            std::string extra;
            if(row>>extra){
                std::cout<<"Invalid format at line "<<line_number<<": "<<line<<"\n";
                continue;
            }
        }
        if(add_record(records,r.subject,r.minutes)){
            continue;
        }else{
            std::cout << "Illegal value at line "
          << line_number << ": " << line << "\n";
            continue;
        }
    }
    return records;
}
int sum_minute
(const std::vector<Record>& records){
    int sum=0;
    for(const Record& r: records){
        sum+=r.minutes;
    }
    return sum;
}
int max_minutes
(const std::vector<Record>& records){
    int max=0;
    for(const Record& r:records){
        if(r.minutes>=max){
            max=r.minutes;
        }
    }
    return  max;
}
bool add_record(
    std::vector<Record>& records,
    const std::string& subject,
    int minutes
){  if(!(subject.empty())&&minutes>0){
    Record record={subject,minutes};
    records.push_back(record);
    return true;
}else{
    return false;
}
}
int main(){
    std::vector<Record> records =
    load_records("build/records_test.txt");
    for(const Record& r:records){
        std::cout<<r.subject<<" "<<r.minutes<<"mins\n";
    }
    std::cout<<"loaded records: "<<records.size()<<"\n";
    std::cout << "Total minutes: "
          << sum_minute(records) << "\n";

    std::cout << "Max minutes: "
          << max_minutes(records) << "\n";
    std::vector<Record> test_records;
    bool first = add_record(test_records, "cpp", 30);
    bool second = add_record(test_records, "math", 0);
    bool third = add_record(test_records, "", 45);
    std::cout<<first<<second<<third<<"\n"<<test_records.size();
}