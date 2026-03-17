#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class Column
{
    public: 
    string Name;
    string Type;
    unsigned int Constraints;

    Column(string name,string type,unsigned int constr)
    {
        Name=name;
        Type=type;
        Constraints=constr;
    }
};
class Row
{
    public:
    vector<string> values;
};
class Table
{
    public:
    string Tablename;
    vector<Column> columns;
    vector<Row*> rows;

    Table(string name)
    {
        Tablename = name;
    }
    ~Table()
    {
        for(Row* r : rows)
        {
            delete r;
        }
    }
};
void CreateTable(Table*& table)
{
    string name;
    cout<<"Enter table name: ";
    cin>>name;
    table = new Table(name);

    int col;
    cout<<"Number of Columns: ";
    cin>>col;

    for(int i=0;i<col;i++)
    {
        string cname,ctype;
        unsigned int constraints;

        cout<<"Column name: ";
        cin>>cname;
        cout<<"Type(int/string): ";
        cin>>ctype;
        cout<<"Constraint flag(1=PK 2=NotNull 4=Unique): ";
        cin>>constraints;

        table->columns.push_back(Column(cname,ctype,constraints));
    }
    cout<<"Table Created Successfully\n";

}
void InsertRow(Table* table)
{
    if(table == NULL)
    {
      cout<<"No table exists\n";
      return;
    }
    Row* r = new Row();
    for(int i = 0; i<table->columns.size();i++)
    {
        string value;
        cout<<"Enter "<<table->columns[i].Name<<" : ";
        cin>>value;
        r->values.push_back(value);

    }
    table->rows.push_back(r);
    cout<<"Record Inserted\n";
}
void SelectAll(Table* table)
{
   if(table==NULL)
    {
        cout<<"No table\n";
        return;
    }
    for(auto c: table->columns)
    {
        cout<<c.Name<<"\t";
    }
    cout<<endl;
    for(Row* r : table->rows)
    {
        for(string v : r->values)
        {
            cout<<v<<"\t";
        }
        cout<<endl;
    }
}
void Savetofile(Table* table)
{
    ofstream file("Database.txt");

    file<<"Table "<<table->Tablename<<endl;
    for(auto c: table->columns)
    {
        file<<c.Name<<" "<<c.Type<<" "<<c.Constraints<<endl;
    }
    file<<"DATA"<<endl;
    for(Row* r : table->rows)
    {
        for(string v: r->values)
        {
            file<<v<<" ";
        }
        file<<endl;
    }
    file.close();
    cout<<"Saved to file\n";
}
int main()
{
    Table* table = NULL;
    int choice;
    while(true)
    {
        cout<<"\n1.Create Table\n";
        cout<<"2.Insert Table\n";
        cout<<"3.Select\n";
        cout<<"4.Save\n";
        cout<<"5.Exit\n";

        cin>>choice;
        if(choice == 1)
        {
            CreateTable(table);
        }
        else if(choice == 2)
        {
            InsertRow(table);
        }
         else if(choice == 3)
        {
            SelectAll(table);
        }
         else if(choice == 4)
        {
            Savetofile(table);
        }
        else
        {
            break;
        }
    }  
    delete table;
    return 0; 
}