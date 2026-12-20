#include <chrono>
#include<iostream>
#include<fstream>
#include<vector>
#include<stdexcept>
#include<string>
#include<exception>
#include<sstream>
#include<ctime>
#include<iomanip>
using namespace std;

namespace {
    struct students {
        string id,name;
    };
}

namespace {
    class studentManager {
    protected:
        string stu_path;
        static void load_students(const string &st_path) {
            ifstream fo(st_path);
            if (!fo.is_open()) {
                throw runtime_error("Can't open file!\n");
            }

            string line;
            while (getline(fo,line)) {
                if (line.back()=='\r') {
                    line.pop_back();
                }

                // const auto pos= line.find('\t');
                // if (pos!=string::npos) {
                //     const string x= line.substr(0,pos);
                //     const string y= line.substr(pos+1);
                //
                //     students s;
                //     s.id= x;
                //     s.name= y;
                //     St.push_back(s);
                // }
                students s;
                stringstream ss(line);
                if (getline(ss,s.id,'\t') &&
                    getline(ss,s.name,'\t')) {
                    St.push_back(s);
                }
            }
        }

    public:
        explicit studentManager(const string &path) {
            this->stu_path= path;
            load_students(path);
        }

        inline static vector<students> St;
        [[nodiscard]] int total_student_with_card() const{
            ifstream fo(stu_path);
            if (!fo.is_open()) {
                throw runtime_error("Can't open file!\n");
            }

            int n=0;
            string line;
            while (getline(fo,line)) {
                if (!line.empty()) {
                    n++;
                }

                if (line.back()=='\r') {
                    line.pop_back();
                }
            }
            fo.clear();
            fo.seekg(0,ios::beg);
            return n;
        }

        void add_student(const string &id, const string &name) {
            int n= total_student_with_card();
            for (int i=0; i<n; i++) {
                if (id==St[i].id) {
                    throw runtime_error("Can't make new card. Id already exists.\n");
                }
            }
            St.push_back({id,name});

            ifstream check(stu_path,ios::ate);
            if (!check.is_open() || check.tellg()<=0) {
                throw runtime_error("Can't open file!\n");
            }

            char last;
            check.seekg(-1,ios::end);
            check.get(last);

            ofstream out(stu_path,ios::app);
            if (!out) {
                throw runtime_error("Can't append file!\n");
            }

            if (last!='\n') {
                out<<"\n";
            }
            out<<id<<"\t"<<name<<endl;

            if (!out.good()) {
                throw runtime_error("Writing was not successful\n");
            }
        }
    };
}

namespace {
    struct books {
        string id, name, author, publication;
        int copy=0;
    };
}

namespace {
    class bookManager {
    protected:
        string book_path;
        static void load_books(const string &bk_path) {
            string line;

            ifstream fo(bk_path);
            if (!fo.is_open()) {
                throw runtime_error("Can't open file!\n");
            }

            while (getline(fo,line)) {
                if (line.empty()) {
                    continue;
                }

                if (line.back()=='\r') {
                    line.pop_back();
                }

                books B;
                string copies;
                stringstream ss(line);
                if (getline(ss,B.id,'\t') &&
                    getline(ss,B.name,'\t') &&
                        getline(ss,B.author,'\t') &&
                            getline(ss,B.publication,'\t') &&
                                getline(ss,copies,'\t')) {
                    B.copy= stoi(copies);
                    Book.push_back(B);
                }
            }
        }

    public:
        explicit bookManager(const string &path) {
            this->book_path= path;
            load_books(path);
        }
        inline static vector<books> Book;

        [[nodiscard]] int total_unique_books() const {
            string line;
            int n=0;

            ifstream fo(book_path);
            if (!fo.is_open()) {
                throw runtime_error("Can't open file!\n");
            }

            while (getline(fo,line)) {
                if (line.empty()) {
                    continue;
                }
                if (line.back()=='\r') {
                    line.pop_back();
                }

                n++;
            }
            fo.clear();
            fo.seekg(0,ios::beg);
            return n;
        }

        void add_book(const string &id, const string &name, const string &author,
            const string &pub, const int &copy) {
            int n= total_unique_books();

            for (int i=0; i<n; i++) {
                if (Book[i].id==id) {
                    Book[i].copy+=copy;

                    ofstream out(book_path);
                    if (!out.is_open()) {
                        throw runtime_error("Error! Can't open file.\n");
                    }

                    for (int j=0; j<n; j++) {
                        out<<Book[j].id<<"\t"<<Book[j].name<<"\t"<<Book[j].author<<"\t"
                        <<Book[j].publication<<"\t"<<Book[j].copy<<endl;
                    }
                    return;
                }
            }

            Book.push_back({id, name, author, pub, copy});

            char last='\n';
            ifstream check(book_path,ios::ate);
            if (check.is_open() && check.tellg()>0) {
                check.seekg(-1,ios::end);
                check.get(last);
            }

            ofstream out(book_path,ios::app);
            if (last!='\n') {
                out<<"\n";
            }

            out<<id<<"\t"<<name<<"\t"<<author<<"\t"<<pub<<"\t"<<copy<<"\n";
            if (!out.good()) {
                throw runtime_error("File writing was not successful!\n");
            }
        }

        [[nodiscard]] int total_books() const {
            const int n= total_unique_books();
            int s=0;
            for (int i=0; i<n; i++) {
                s+=Book[i].copy;
            }
            return s;
        }
    };
}

static string get_todays_date() {
    time_t now= time(nullptr);
    tm local_tm{

    };
    localtime_s(&local_tm,&now);

    int yr= local_tm.tm_year+1900;
    int mo= local_tm.tm_mon+1;
    int day= local_tm.tm_mday;

    ostringstream oss;
    oss<<setw(2)<<setfill('0')<<day<<"-"<<setw(2)<<setfill('0')<<mo<<"-"<<yr;

    return oss.str();
}

static bool is_leap_year(const int &yr) {
    if (yr%400==0) {
        return true;
    }
    if (yr%100!=0 && yr%4==0) {
        return true;
    }
    return false;
}

static string get_fixed_date(const string &s, const int &n) {
    int yr= stoi(s.substr(6,4));
    int day= stoi(s.substr(0,2));
    int month= stoi(s.substr(3,2));

    // here
    int add= n;
    while (true) {
        if (add==0) {
            break;
        }

        vector<int>days_in_month={31,28,31,30,31,30,31,31,30,31,30,31};
        if (is_leap_year(yr)) {
            days_in_month[1]++;
        }

        int possible= days_in_month[month-1]-day;
        // cout<<possible<<endl;
        if (add<=possible) {
            day+=add;
            add=0;
        }
        else {
            day=1;
            month++;
            if (month>12) {
                month=1;
                yr++;
            }
            add-=possible+1;
        }
    }

    ostringstream oss;
    oss<<setw(2)<<setfill('0')<<day<<"-"<<setw(2)<<setfill('0')<<month<<"-"<<yr;
    return oss.str();
}

namespace {
    struct borrow {
        string stu_id, stu_name, book_id, book_name, b_date, f_date, r_date;
    };
}

namespace {
    class borrowManager: public studentManager, public bookManager {
    protected:
        string borrow_path;
        static void load_borrows(const string &br_path) {
            ifstream fo(br_path);
            string line;
            if (!fo.is_open()) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            borrow b;
            while (getline(fo,line)) {
                if (line.empty()) {
                    continue;
                }

                if (line.back()=='\t') {
                    line.pop_back();
                }

                stringstream ss(line);
                if (getline(ss,b.stu_id,'\t') &&
                    getline(ss,b.stu_name,'\t') &&
                    getline(ss,b.book_id,'\t') &&
                    getline(ss,b.book_name,'\t') &&
                    getline(ss,b.b_date,'\t') &&
                    getline(ss,b.f_date,'\t') &&
                    getline(ss,b.r_date,'\t')) {
                    Br.push_back(b);
                }
            }
        }

    public:
        inline static vector<borrow>Br;
        explicit borrowManager(const string &stu_path, const string &book_path, const string &borrow_path)
        : studentManager(stu_path), bookManager(book_path){
            this->borrow_path= borrow_path;
            load_borrows(borrow_path);
        }

        [[nodiscard]] int total_borrow() const {
            ifstream fo(borrow_path);
            string line;
            if (!fo.is_open()) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            int n=0;
            while (getline(fo,line)) {
                if (line.empty()) {
                    continue;
                }
                if (line.back()=='\t') {
                    line.pop_back();
                }
                n++;
            }

            fo.clear();
            fo.seekg(0,ios::beg);
            return n;
        }

        [[nodiscard]] int not_returned() const {
            const int n= total_borrow();
            int s=0;
            for (int i=0; i<n; i++) {
                if (Br[i].r_date=="NOT RETURNED") {
                    s++;
                }
            }
            return s;
        }

        void add_borrow(const string &stu_id, const string &book_id, const int &n) {
            borrow b;
            const string b_date= get_todays_date();
            const string f_date= get_fixed_date(b_date,n);

            bookManager bm(book_path);
            int books= bm.total_unique_books();

            studentManager sm(stu_path);
            int student= sm.total_student_with_card();
            int s_idx=0, b_idx=0;

            for (int i=0; i<student; i++) {
                if (stu_id==St[i].id) {
                    s_idx=i;
                    break;
                }
            }

            for (int i=0; i<books; i++) {
                if (book_id==Book[i].id) {
                    b_idx=i;
                    break;
                }
            }

            b.stu_id= stu_id;
            b.stu_name=St[s_idx].name;
            b.book_id=book_id;
            b.book_name=Book[b_idx].name;
            b.b_date=b_date;
            b.f_date=f_date;
            b.r_date="NOT RETURNED";

            Br.push_back(b);

            ifstream check(borrow_path,ios::ate);
            if (!check.is_open() || check.tellg()<=0) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            char last;
            check.seekg(-1,ios::end);
            check.get(last);

            ofstream out(borrow_path,ios::app);
            if (!out.is_open()) {
                throw runtime_error("Error! File opening failed.\n");
            }

            if (last!='\n') {
                out<<"\n";
            }

            out<<stu_id<<"\t"<<b.stu_name<<"\t"<<book_id<<"\t"<<b.book_name<<"\t"<<b_date<<"\t"
            <<f_date<<"\t"<<b.r_date<<endl;

            if (!out.good()) {
                throw runtime_error("Error! Failed to write.\n");
            }
        }

        void approve_return(const string &stu_id, const string &book_id) {
            int n= total_borrow();
            bool found= false;
            for (int i=0; i<n; i++) {
                if (Br[i].stu_id==stu_id && Br[i].book_id==book_id && Br[i].r_date=="NOT RETURNED") {
                    Br[i].r_date= get_todays_date();
                    found= true;
                    break;
                }
            }

            if (!found) {
                throw runtime_error("Error! No borrow issue of this book is found.\n");
            }

            ofstream out(borrow_path);
            if (!out.is_open()) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            for (int i=0; i<n; i++) {
                out<<Br[i].stu_id<<"\t"<<Br[i].stu_name<<"\t"<<Br[i].book_id<<"\t"<<Br[i].book_name
                <<"\t"<<Br[i].b_date<<"\t"<<Br[i].f_date<<"\t"<<Br[i].r_date<<endl;
            }

            if (!out.good()) {
                throw runtime_error("Error! Writing operation failed.\n");
            }
        }
    };
}

namespace {
    struct count_book {
        string book_id;
        int cnt=0;
    };
}

namespace {
    class book_count_manager: public borrowManager {
    protected:
        string bc_path;
        void write_books_count(const string &bcp) {
            ofstream fo(bcp);
            if (!fo.is_open()) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            int ub= total_unique_books();
            int tb= total_borrow();

            for (int i=0; i<ub; i++) {
                count_book c;
                int tmp= Book[i].copy;
                for (int j=0; j<tb; j++) {
                    if (Book[i].id==Br[j].book_id) {
                        tmp--;
                    }
                }
                c.cnt=tmp;
                c.book_id=Book[i].id;
                // c.book_name=Book[i].name;
                // c.author=Book[i].author;
                // c.publication=Book[i].publication;
                // cb.push_back(tmp);
                cb.push_back(c);
            }

            for (int i=0; i<ub; i++) {
                fo<<Book[i].id<<"\t"<<Book[i].name<<"\t"<<Book[i].author<<"\t"<<Book[i].publication
                <<"\t"<<cb[i].cnt<<endl;
            }

            if (!fo.good()) {
                throw runtime_error("Error! Writing was not successful.\n");
            }
        }

    public:
        inline static vector<count_book> cb;
        explicit book_count_manager(const string &stu_path, const string &book_path,
            const string &borrow_path, const string &bc_path):
        borrowManager(stu_path, book_path, borrow_path) {
            this->bc_path=bc_path;
            write_books_count(bc_path);
        }

        void borrow_with_check(const string &stu_id, const string &book_id, const int &n) {
            int m= total_unique_books();
            for (int i=0; i<m; i++) {
                if (Book[i].id==book_id) {
                    if (cb[i].cnt>0) {
                        cb[i].cnt--;
                        add_borrow(stu_id,book_id,n);

                        ofstream out(bc_path);
                        if (!out.is_open()) {
                            throw runtime_error("Error! Failed to open file.\n");
                        }

                        for (int j=0; j<m; j++) {
                            out<<Book[j].id<<"\t"<<Book[j].name<<"\t"<<Book[j].author<<"\t"
                            <<Book[j].publication<<"\t"<<cb[j].cnt<<endl;
                        }

                        if (!out.good()) {
                            throw runtime_error("Error! Writing was not successful.\n");
                        }
                        break;
                    }
                    throw runtime_error("Book is not available to borrow.\n");
                }
            }
        }

        void take_return(const string &stu_id, const string &book_id) {
            int m= total_unique_books();
            for (int i=0; i<m; i++) {
                if (Book[i].id==book_id) {
                    cb[i].cnt++;
                    approve_return(stu_id,book_id);

                    ofstream out(bc_path);
                    if (!out.is_open()) {
                        throw runtime_error("Error! Failed to open file.\n");
                    }

                    for (int j=0; j<m; j++) {
                        out<<Book[j].id<<"\t"<<Book[j].name<<"\t"<<Book[j].author<<"\t"
                        <<Book[j].publication<<"\t"<<cb[j].cnt<<endl;
                    }

                    if (!out.good()) {
                        throw runtime_error("Error! Writing was not successful.\n");
                    }
                    break;
                }
            }
        }
    };
}

static int days_from_1970(int d, int m, int y) {
    if (m<=2) {
        y--;
    }
    int era= y/400;
    int yoe= y-era*400;
    int mp=(m+9)%12;
    int doy= (153*mp+2)/5+d-1;
    int doe= yoe*365+ yoe/4 - yoe/100+doy;
    return static_cast<int>(1ll*era*146097+1ll*doe-1ll*719468);
}

static int calculate_days(const string &a, const string &b) {
    int d1= stoi(a.substr(0,2));
    int d2= stoi(b.substr(0,2));
    int m1= stoi(a.substr(3,2));
    int m2= stoi(b.substr(3,2));
    int y1= stoi(a.substr(6));
    int y2= stoi(b.substr(6));

    return days_from_1970(d2,m2,y2)-days_from_1970(d1,m1,y1);
}

static int calculate_fine(const string &f_date, const string &date) {
    const int days= calculate_days(f_date,date);
    if (days<0) {
        return 0;
    }

    int fine=0;
    vector<int>days_list={7,15,50};
    vector<int>fine_list={5,20,30};

    if (days<=days_list[0]) {
        fine+=fine_list[0];
    }
    else if(days<=days_list[1]) {
        fine+=fine_list[1];
    }
    else {
        fine+=fine_list[2]*(days/days_list[2]+1);
    }
    return fine;
}

namespace {
    struct details {
        string stu_id;
        int borrowed=0, returned=0, fine=0;
    };
}

namespace {
    class details_manager: public book_count_manager {
    protected:
        string dm_path;
        void load_details(const string &dmp) {
            int n= total_student_with_card();
            int m= total_borrow();
            const string today= get_todays_date();

            for (int i=0; i<n; i++) {
                details dt;
                dt.stu_id=St[i].id;
                for (int j=0; j<m; j++) {
                    if (St[i].id==Br[j].stu_id) {
                        dt.borrowed++;
                        if (Br[j].r_date!="NOT RETURNED") {
                            dt.returned++;
                            dt.fine+=calculate_fine(Br[j].f_date,Br[j].r_date);
                        }
                        else {
                            dt.fine+=calculate_fine(Br[j].f_date,today);
                        }
                    }
                }
                d.push_back(dt);
            }

            ofstream out(dm_path);
            if (!out.is_open()) {
                throw runtime_error("Error! Failed to open file.\n");
            }

            for (int i=0; i<n; i++) {
                out<<d[i].stu_id<<"\t"<<St[i].name<<"\t"<<d[i].borrowed<<"\t"<<d[i].returned<<"\t"
                <<d[i].borrowed-d[i].returned<<"\t"<<d[i].fine<<endl;
            }

            if (!out.good()) {
                throw runtime_error("Error! Failed to write in file.\n");
            }
        }

    public:
        inline static vector<details>d;
        explicit details_manager(const string &stu_path, const string &book_path,
            const string &borrow_path, const string &bc_path, const string &dm_path):
        book_count_manager(stu_path,book_path,borrow_path,bc_path) {
            this->dm_path= dm_path;
            load_details(dm_path);
        }
    };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    try {
        const string path= "File3_students.txt";
        studentManager sm(path);
        // cout<<sm.total_student_with_card()<<endl;
        // sm.add_student("STU152","Taskin Ahamed");
        // cout<<studentManager::St[15].id<<endl;
        const string path2= "File1_books.txt";
        bookManager bm(path2);
        // cout<<bm.total_unique_books()<<endl;
        // cout<<bm.total_books()<<endl;
        // bm.add_book("B002","Computer Networks","Andrew Tanenbaum","Pearson",2);
        // cout<<get_todays_date()<<endl;
        // cout<<set_fixed_date("19-12-2026",567)<<endl;
        const string path3= "File2_borrow.txt";
        borrowManager bM(path,path2,path3);
        // bM.add_borrow("STU001","B002",15);
        const string path4= "File4_count.txt";
        book_count_manager bcm(path,path2,path3,path4);
        bcm.take_return("STU079","B090");
        const string path5= "File5_details.txt";
        details_manager dM(path,path2,path3,path4,path5);
    }
    catch (const exception &e){
        cerr<<e.what()<<endl;
    }
}