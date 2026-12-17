#include<iostream>
#include<map>
#include<string>
#include<fstream>
using namespace std;
class student
{
    private:
    int roll;
    public:
    string name,branch,semester;
    int Enter_student();
    int search_student();
    int delete_student();
    int update_student();
    int show_all_student();

};
int student::Enter_student()
{
     string dot="Student_data.txt";
    map<int,map<string,string>>student;
    ifstream check(dot);
    bool isEmpty=(!check.good())||(check.peek()==ifstream::traits_type::eof());
    check.close();
    int summ;
    cout<<"enter number of students you Want to enter: ";
    if(!(cin>>summ)||summ<0)
    {
        cout<<"invalid count! "<<endl;
        return 1;
    };
  
    for(int i=0;i<summ;++i)
    {
        string name,branch;int roll;
        cout<<"enter student roll no.: ";
        if(!(cin>>roll))
        {
            cout<<"Invalid roll no! "<<endl;
            return 1;
        };
        cin.ignore(1000,'\n');
        bool isDuplicate = (student.find(roll) != student.end());

        
        if (!isDuplicate && !isEmpty) {
            ifstream infile(dot);
            string headerLine, restOfLine;
            getline(infile, headerLine); 
            getline(infile, headerLine); 

            int savedRoll;
            while (infile >> savedRoll) {
                if (savedRoll == roll) {
                    isDuplicate = true;
                    break;
                }
                getline(infile, restOfLine);
            }
            infile.close();
        }

        if (isDuplicate) {
            cout << "Roll number " << roll << " already exists! Please enter a different roll no.\n";
            --i;
            continue;
        }
        cout<<"enter student name: ";
        getline(cin,name);
        cout<<"enter student branch: ";
        getline(cin,branch);
        student[roll]["name"]=name;
        student[roll]["branch"]=branch;

    }
    
    ofstream off(dot,ios::app);
    if(!off)
    {
        cout<<"can't open file! "<<endl;
        return 1;
    }
    if(isEmpty)
    {
    off<<"rollno."<<"    "<<"name: "<<"     "<<"branch: "<<"    "<<endl;
    off<<"======================================================"<<endl;
    }
    
    for(const auto& [roll,details]:student)
    {
       

        off<<roll<<"      "<<details.at("name")
        <<"     "<<details.at("branch")<<"\n";
        cout<<"student registered successfully! "<<endl;
    }
    
    off.close();
   
    return 0;
}
int student::search_student()
{
    map<int, map<string, string>>data;
  
    ifstream iff("Student_data.txt");
    if(!iff)
    {
     cout<<"can't open file: "<<endl;
     return 1;
    }
    string skip;
    getline(iff,skip);
    getline(iff,skip);
    int roll;
    string name,branch;
    while(iff>>roll>>name>>branch)
    {
     data[roll]["name"]=name;
     data[roll]["branch"]=branch;
    }
    iff.close();
    int num;
    cout<<"enter student roll no: ";
    if(!(cin>>num))
    {
        cout<<"invalid rollno! "<<endl;
        return 1;
    }
    auto it = data.find(num);
    if(it != data.end())
    {
     cout<<"name: "<<it->second["name"]<<endl;
     cout<<"branch: "<<it->second["branch"]<<endl;
    }else
    {
     cout<<"can't find the student! "<<endl;

    }

return 0;
}
int student::delete_student()
{
     map<int, map<string, string>>data;
  
    ifstream iff("Student_data.txt");
    if(!iff)
    {
     cout<<"can't open file: "<<endl;
     return 1;
    }
    string skip,Skip;
    getline(iff,skip);
    getline(iff,Skip);
    int roll;
    string name,branch;
    while(iff>>roll>>name>>branch)
    {
     data[roll]["name"]=name;
     data[roll]["branch"]=branch;
    }
    iff.close();
    int num;
    cout<<"enter student roll no: ";
    if(!(cin>>num))
    {
        cout<<"invalid rollno! "<<endl;
        return 1;
    }
    if(data.erase(num)==0)
    {
        cout<<"can't find the studdent! ";
        return 1;
    }
    ofstream pipe("Student_data.txt",ios::trunc);
    if(!skip.empty()||!Skip.empty())
    {
        pipe<<skip<<"\n"<<skip<<"\n";
    }
    for(const auto& entry:data)
    {
        pipe<<entry.first<<" "
            <<entry.second.at("name")<<" "
            <<entry.second.at("branch")<<"\n";
    }
    pipe.close();
    cout<<"student deletd successfully! ";
return 0;
}
int student::update_student()
{
    map<int, map<string, string>>data;
  
    ifstream iff("Student_data.txt");
    if(!iff)
    {
     cout<<"can't open file: "<<endl;
     return 1;
    }
    string skip,Skip;
    getline(iff,skip);
    getline(iff,Skip);
    int roll;
    string name,branch;
    while(iff>>roll>>name>>branch)
    {
     data[roll]["name"]=name;
     data[roll]["branch"]=branch;
    }
    iff.close();
    int num;
    cout<<"enter student roll no: ";
     if(!(cin>>num))
    {
        cout<<"invalid rollno! "<<endl;
        return 1;
    }
    if(data.find(num)!=data.end())
    {
        int choose;
        cout<<"What field you want to change\n"<<endl;
        cout<<"1.Name\n";
        cout<<"2.Branch\n";
        cin>>choose;
        if(choose==1)
        {
            cout<<"old name"<<data[num]["name"]<<endl;
            cout<<"enter new name: ";
            cin>>data[num]["name"];
        }
        else if(choose==2)
        {
            cout<<"old branch: "<<data[num]["branch"]<<endl;
            cout<<"enter new branch: ";
            cin>>data[num]["branch"];
        }
        else{
            cout<<"didn't do any update "<<endl;
            return 0;
        }
        ofstream out("Student_data.txt");
        if(!skip.empty()||!Skip.empty())
        {
            out<<skip<<"\n"<<Skip<<"\n";
        }
        for(auto const& pop: data){
            int p=pop.first;
            out<<p<<"\t"<<data[p]["name"]<<"\t"<<data[p]["branch"]<<"\n";

        }
        out.close();
        cout<<"student updated successfully! ";
    }
    else
    {
        cout<<"can't find the roll no. ?";
    }
    return 0;
}
int student::show_all_student()
{
    
    ifstream sum("Student_data.txt");
    if (!sum)
    {
        cout<<"can't find data\n";
        return 1;
    }
    string show;
    while(getline(sum,show))
    {
        cout<<show<<endl;
    }
    sum.close();
    return 0;
}
int main()
{
    int choice;
    student s;
     do{
            cout<<"==========Welcome to student management system===========\n";
            cout<<"\n1.Add a new student\n2.Show all students\n3.Search for a student\n4.delete a student\n5.update any student data\n6.exit from the program\nenter your choice: ";
            cin>>choice;
            
            switch(choice)
            {
                case 1:
                    s.Enter_student();
                    break;
                case 2:
                    s.show_all_student();
                    break;
                case 3:
                    s.search_student();
                    break;
                case 4:
                    s.delete_student();
                    break;
                case 5:
                    s.update_student();
                    break;
                case 6:
                    cout<<"exiting from the program!\n\t\t\tTHANKYOU!";
                    break;
                default:
                     cout<<"enter valid choice"<<endl;
            };
        } while(choice!=6);
      
    return 0;
}