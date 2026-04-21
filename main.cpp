#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <map>
#include <sstream>

using namespace std;

using Command = function<void(const list<string>&)>;

class Entity{
    int nivel = 0;
    int vida = 0;
    string nombre;
public:
    Entity() = default;

    void healing(const int& v){
        vida += v;
        cout << "Vida ejecutada, curacion de "<< v << endl;
    }

    void level (const int& l){nivel += l;}
};

class CommandCenter{
    Entity& Ent;
    map<string, Command> comandos;
public:
    CommandCenter(Entity& e): Ent(e){}

    void registerCommand(const string& nombre, Command com){
        comandos[nombre] = com;
    }

    void execute(const string& nombre,const list <string>& args){
        comandos[nombre](args);
    }

    void status(const list<string>& args){
        cout << "Lista de comandos:" << endl;
        for(map<string, Command>::iterator i = comandos.begin(); i != comandos.end(); i++){
            cout << i ->first << endl;
        }
        cout << "Cantidades usadas:" << endl;
        for(auto i = args.begin(); i != args.end(); i++){
            cout << *i << endl;
        }
    }

    /*
    void registerMacro (
            const string & name,
            const list < pair <string ,list <string>> >& steps
    );
    void executeMacro ( const string& name ) ;
    */
};

//Funcion libre
void niveles(Entity& e,const list<string>& args){
    int lev = stoi(args.back());
    cout << "Nivel subido en: " << lev << endl;
}

//Functor
struct Contador{
    Entity& E;
    int count = 0;

    Contador(Entity& e) : E(e){}

    void operator() (const list<string>& args){
        count++;
        cout << "Contador ejecutado " << count << " veces" << endl;
    }

};

int main() {

    Entity entidad;
    CommandCenter center(entidad);
    Contador cont(entidad);

    list <string> args ;

    //lambda
    center.registerCommand("heal",[&entidad](const list<string>& args){
        int num = stoi(args.back());
        entidad.healing(num);
    });

    //> heal 7
    args.push_back("7") ;
    center.execute("heal", args);

    //> heal 12
    args.push_back("12") ;
    center.execute("heal", args);

    //> heal 41
    args.push_back("41") ;
    center.execute("heal", args);

    center.registerCommand("count", cont);
    center.execute("count", args);
    center.execute("count", args);
    center.execute("count", args);



    center.registerCommand("level", [&entidad](const list<string>& args){
        niveles(entidad, args);
    });

    //level 4
    args.push_back("4");
    center.execute("level", args);

    //level 25
    args.push_back("25");
    center.execute("level", args);

    //level 33
    args.push_back("33");
    center.execute("level", args);

    center.registerCommand("status", [&center](const list<string>& args){
        center.status(args);
    });
    center.execute("status", args);


    string linea;
    string comando;
    string cantidad;
    while (true) {
        cout << ">  ";
        getline(cin, linea);

        if (linea == "end"){break;}

        istringstream iss(linea);

        iss >> comando >> cantidad;
        args.push_back(cantidad);

        center.execute(comando, args);
    }
    return 0;
}
