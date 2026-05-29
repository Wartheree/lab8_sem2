//
// Created by danil on 22.05.2026.
//
//
// Created by danil on 14.04.2026.
//
#include<string>
#include<iostream>
#include<vector>
#include<deque>
#include<unordered_set>
#include<fstream>
#include<sstream>
#include<set>
class Student {
private:
    std::string name;
    std::string group;
    int record_book_number;
    int *grades;
public:
    Student(){grades=new int[4];}
    Student(std::string name, std::string group, int record_book_number, int new_grades[4]) : name(name), group(group), record_book_number(record_book_number) {
        grades=new int[4];
        for (int i = 0; i < 4; i++) grades[i] = new_grades[i];
    }
    ~Student(){delete[] grades;}
    Student(const Student &oth) {
        name=oth.name;
        group=oth.group;
        record_book_number=oth.record_book_number;
        grades=new int[4];
        for(int i=0;i<4;i++){grades[i]=oth.grades[i];}
    }
    Student& operator=(const Student &oth) {
        if (this == &oth) return *this;
        delete[] grades;
        name=oth.name;
        group=oth.group;
        record_book_number=oth.record_book_number;
        grades=new int[4];
        for(int i=0;i<4;i++){grades[i]=oth.grades[i];}
        return *this;
    }
    Student(Student&& oth) {
        name=oth.name;
        group=oth.group;
        record_book_number=oth.record_book_number;
        grades=oth.grades;
        oth.grades=nullptr;
    }
    Student& operator=(Student&& oth) {
        if (this == &oth) return *this;
        delete[] grades;
        name=oth.name;
        group=oth.group;
        record_book_number=oth.record_book_number;
        grades=oth.grades;
        oth.grades=nullptr;
        return *this;
    }
    float get_average() const{
        return (grades[0]+grades[1]+grades[2]+grades[3])/4.0;
    }
    friend std::ostream& operator<<(std::ostream& os, const Student& st) {
        os<<st.name<<" "<<st.group<<" "<<st.record_book_number<<" "<<st.grades[0]<<" "<<st.grades[1]<<" "<<st.grades[2]<<" "<<st.grades[3];
        return os;
    }
    bool operator<(const Student& oth) const {
        return this->get_average()<oth.get_average();
    }
    bool operator==(const Student& oth) const {
        if (name!=oth.name || group!= oth.group || record_book_number != oth.record_book_number) return false;
        for(int i=0;i<4;i++) {
            if (grades[i]!=oth.grades[i]) return false;
        }
        return true;
    }
    std::string get_name() const {return name;}
    std::string get_group() const {return group;}
    int get_record_book_number() const {return record_book_number;}
    int *get_grades() const {return grades;}

};

struct Student_hasher {
    std::hash<std::string> name_hash;
    std::hash<std::string> group_hash;
    std::hash<int> record_book_number_hash;
    std::hash<int> grades_hash;

    size_t operator()(const Student& ob) const {
        const size_t coef= 2946901;
        return coef*coef*coef*name_hash(ob.get_name())+
            coef*coef*group_hash(ob.get_group())+
            record_book_number_hash(ob.get_record_book_number())+
            coef*coef*coef*grades_hash(ob.get_grades()[0]) + coef*coef*grades_hash(ob.get_grades()[1]) + coef*grades_hash(ob.get_grades()[2]) + grades_hash(ob.get_grades()[3])
            ;
    }
};

int main() {
    std::ifstream input("input.txt");
    if (!input.is_open()) {std::cerr<<"file not found"; return 1;}
    std::string line;
    std::string name;
    std::string group;
    int record_book_number;
    int *grades=new int[4];

    std::set<Student> students_set;
    std::unordered_set<Student, Student_hasher> students_un_set;

    while (std::getline(input,line)) {
        std::stringstream read_line(line);
        read_line >> name >> group >> record_book_number>>grades[0]>>grades[1]>>grades[2]>>grades[3];
        students_set.insert(Student(name,group,record_book_number,grades));
        students_un_set.insert(Student(name,group,record_book_number,grades));
    }
    delete[] grades;
    input.close();

    std::cout<<"given set: "<<std::endl;
    for (auto pos: students_set) {std::cout<<pos<<std::endl;}
    std::cout<<std::endl;

    std::cout<<"unordered set: "<<std::endl;
    for (auto pos: students_un_set) {std::cout<<pos<<std::endl;}

    return 0;
}