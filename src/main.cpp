//**************************************************************
//                HEADER FILE USED IN PROJECT
//**************************************************************
// Adopted to modern C++ standards and cross-platform compatibility
// Old Turbo C++ headers - commented for modern C++ compatibility
// #include<iostream.h>
// #include<fstream.h>
// #include<process.h>
// #include<iomanip.h>
// #include<string.h>
// #include<conio.h>
// #include<stdio.h>
// #include<dos.h>

// Modern C++ headers
#include<iostream>
#include<fstream>
#include<iomanip>
#include<cstring>
#include<cstdio>
#include<cstdlib>

// Platform-specific headers for getch() implementation
#ifdef _WIN32
    #include<conio.h>  // For _getch() and _getche() on Windows
    #include <direct.h>
#else
    #include<unistd.h> // For Unix/Linux system calls
    #include<sys/stat.h>
    #include<sys/types.h>
#endif

using namespace std;

const string BOOK_FILE = "data/book.dat";
const string STUDENT_FILE = "data/student.dat";
const string TEMP_FILE = "data/temp.dat";

// Function to initialize data directory and files
void initializeDataDirectory() {
    #ifdef _WIN32
        _mkdir("data");
    #else
        mkdir("data", 0777);
    #endif
    
    // Create files if they don't exist
    std::ofstream bookFile(BOOK_FILE, std::ios::app);
    bookFile.close();
    
    std::ofstream studentFile(STUDENT_FILE, std::ios::app);
    studentFile.close();
}


// const string BOOK_FILE = "data/book.dat";
// const string student_FILE = "data/student.dat";

//**************************************************************
//       PLATFORM-SPECIFIC FUNCTION STUBS FOR MODERN C++
//**************************************************************
// These functions replace Turbo C++ specific functions
// In a real implementation, you might want to use:
// - ncurses library for screen manipulation
// - platform-specific APIs for colors and positioning

void clrscr() {
    // Clear screen - Turbo C++ specific function
    // Modern alternative: system("clear") on Unix/Linux/Mac or system("cls") on Windows
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void gotoxy(int x, int y) {
    // Move cursor to position (x,y) - Turbo C++ specific
    // Modern alternative: use ANSI escape sequences or ncurses
    cout << "\033[" << y << ";" << x << "H";
}

void delay(int milliseconds) {
    // Delay function - Turbo C++ specific
    // Modern alternative: use chrono and this_thread::sleep_for
    #ifdef _WIN32
        // Windows Sleep takes milliseconds
        // system("timeout /t 1 /nobreak >nul");
    #else
        // Unix sleep takes seconds, usleep takes microseconds
        // usleep(milliseconds * 1000);
    #endif
    // For compatibility, we'll just do a simple loop
    for(int i = 0; i < milliseconds * 1000; i++) {
        // Simple delay loop
    }
}

char getch() {
    // Get character without echo - Turbo C++ specific
    // Modern alternative: platform-specific implementations
    // This implementation waits for any key press without requiring Enter
    #ifdef _WIN32
        // Windows implementation
        return _getch();
    #else
        // Unix/Linux/Mac implementation
        system("stty raw -echo");
        char ch = getchar();
        system("stty cooked echo");
        return ch;
    #endif
}

char getche() {
    // Get character with echo - Turbo C++ specific
    // This implementation waits for any key press and echoes it
    #ifdef _WIN32
        // Windows implementation
        return _getche();
    #else
        // Unix/Linux/Mac implementation
        system("stty raw");
        char ch = getchar();
        system("stty cooked");
        cout << ch; // Echo the character
        return ch;
    #endif
}

void textcolor(int color) {
    // Set text color - Turbo C++ specific
    // Modern alternative: ANSI color codes or platform-specific APIs
    // This is a stub implementation
}

void textbackground(int color) {
    // Set background color - Turbo C++ specific
    // Modern alternative: ANSI color codes or platform-specific APIs
    // This is a stub implementation
}

// Color constants for compatibility
#define WHITE 7
#define BLACK 0

//**************************************************************
//              UTILITY FUNCTION FOR STRING COMPARISON
//**************************************************************
// strcmpi is not standard - providing cross-platform alternative
int strcmpi(const char* str1, const char* str2) {
    // Case-insensitive string comparison
    while (*str1 && *str2) {
        char c1 = (*str1 >= 'a' && *str1 <= 'z') ? *str1 - 32 : *str1;
        char c2 = (*str2 >= 'a' && *str2 <= 'z') ? *str2 - 32 : *str2;
        if (c1 != c2) return (c1 - c2);
        str1++;
        str2++;
    }
    char c1 = (*str1 >= 'a' && *str1 <= 'z') ? *str1 - 32 : *str1;
    char c2 = (*str2 >= 'a' && *str2 <= 'z') ? *str2 - 32 : *str2;
    return (c1 - c2);
}


//*************************************************************
//            FUNCTION FOR LINE
//*************************************************************

void uline()
{
  cout<<" ";
  for(int i=0; i<78; i++)
  cout<<"_";
}

//**************************************************************
//            CLASSES USED IN PROJECT
//**************************************************************

class book
{
	char bno[6];
	char bname[50];
	char aname[20];
   public:
	void create_book()
	{
		cout<<"\n\t\t  >>NEW BOOK ENTRY<< "<<endl;
		uline();
		cout<<"\n\n\t Enter The Book Number      :\t";
		// gets(bno); // Deprecated in modern C++, unsafe
		cin.getline(bno, sizeof(bno));
		cout<<"\n\t Enter The Name of The Book :\t";
		// gets(bname); // Deprecated in modern C++, unsafe
		cin.getline(bname, sizeof(bname));
		cout<<"\n\t Enter The Author's Name    :\t";
		// gets(aname); // Deprecated in modern C++, unsafe
		cin.getline(aname, sizeof(aname));
		cout<<"\n\n\t -> Book Created";
	}

	void show_book()
	{
		cout<<"\n\t Book Number   :\t";
		// puts(bno); // C function, using cout instead
		cout << bno << endl;
		cout<<"\n\t Book Name     :\t";
		// puts(bname); // C function, using cout instead
		cout << bname << endl;
		cout<<"\n\t Author Name   :\t";
		// puts(aname); // C function, using cout instead
		cout << aname << endl;
		uline();
	}

	void modify_book()
	{
		uline();
		cout<<"\n\t Book Number                  :\t";
		cout<<bno;
		cout<<"\n\t Modify Book Name             :\t";
		// gets(bname); // Deprecated in modern C++, unsafe
		cin.getline(bname, sizeof(bname));
		cout<<"\n\t Modify Author's Name of Book :\t";
		// gets(aname); // Deprecated in modern C++, unsafe
		cin.getline(aname, sizeof(aname));
		uline();
	}

	char* retbno()
	{
		return bno;
	}

	void report()
	{
		 cout<<setw(9)<<bno<<setw(8)<<"|"<<setw(32);
		 cout<<bname<<setw(3)<<"|"<<setw(20)<<aname<<endl;
	}


};         //class ends here


class student
{
	char rollno[6];
	char name[20];
	char stbno[6];
	int token;
   public:
	void create_student()
	{
		clrscr();
		cout<<"\n\t\t >>NEW STUDENT ENTRY<<"<<endl;
		uline();
		cout<<"\n\n Enter The Roll Number         :\t";
		// gets(rollno); // Deprecated in modern C++, unsafe
		cin.getline(rollno, sizeof(rollno));
		cout<<"\n Enter The Name of The Student :\t";
		// gets(name); // Deprecated in modern C++, unsafe
		cin.getline(name, sizeof(name));
		token=0;
		stbno[0]='\0'; // Fixed: was '/0', should be '\0' for null terminator
		cout<<"\n\n Student Record Created....."<<endl;
	}

	void show_student()
	{
		cout<<"\n\t  Roll Number           :\t";
		// puts(rollno); // C function, using cout instead
		cout << rollno << endl;
		cout<<"\n\t  Student Name          :\t";
		// puts(name); // C function, using cout instead
		cout << name << endl;
		cout<<"\n\t  Number of Book issued :\t";
		cout<<token<<endl;
		if(token==1)
			cout<<"\n\t  Issued Book Number    : \t"<<stbno<<endl;
		uline();
	}

	void modify_student()
	{
		uline();
		cout<<"\n\tRoll Number         :\t";
		// gets(rollno); // Deprecated in modern C++, unsafe
		cin.getline(rollno, sizeof(rollno));
		cout<<"\n\tModify Student Name :\t";
		// gets(name); // Deprecated in modern C++, unsafe
		cin.getline(name, sizeof(name));
		uline();
	}

	char* retrollno()
	{
		return rollno;
	}

	char* retstbno()
	{
		 return stbno;
	}

	int rettoken()
	{
		return token;
	}

	void addtoken()
	{
		token=1;
	}

	void resettoken()
	{
		token=0;
	}

	void getstbno(char t[])
	{
		strcpy(stbno,t);
	}

	void report()
	{
		cout<<setw(8)<<rollno<<setw(7)<<"|";
		cout<<setw(25)<<name<<setw(12)<<"|"<<setw(16)<<
token<<endl;
	}

};         //class ends here


//**************************************************************
//    	      GLOBAL DECLARATION FOR STEAM OBJECT AND OBJECT
//**************************************************************

fstream fp,fp1,fp2,fp3;
book bk;
student st;


//**************************************************************
//            BACKGROUND AND TEXT COLOUR FUNCTION
//**************************************************************

void colour()
{ textcolor(WHITE);
  textbackground(BLACK);
}

//**************************************************************
//    	      FUNCTION TO WRITE IN FILE
//**************************************************************

void write_book()
{
	colour();
	char ch;
	fp.open(BOOK_FILE,ios::out|ios::app);
	do
	{
		clrscr();
		bk.create_book();
		fp.write((char*)&bk,sizeof(book));
		cout<<"\n\n  Do you want to add more record (y/n) ? : ";
		cin>>ch;
	}while(ch=='y'||ch=='Y');
	fp.close();
}


void write_student()
{
	colour();
	char ch;
	fp.open(STUDENT_FILE,ios::out|ios::app);
	do
	{
		st.create_student();
		fp.write((char*)&st,sizeof(student));
		cout<<"\n\n  Do you want to add more record (y/n) ? :\t";
		cin>>ch;
	}while(ch=='y'||ch=='Y');
	fp.close();
}





//**************************************************************
//    	      FUNCTION TO READ SPECIFIC RECORD FROM FILE
//**************************************************************

void display_spb(char n[])
{
	colour();
	cout<<"\n\n\t\t >>BOOK DETAILS<<"<<endl;
	uline();
	cout<<"\n";
	int flag=0;
	fp.open(BOOK_FILE,ios::in);
	while(fp.read((char*)&bk,sizeof(book)))
	{
		if(strcmpi(bk.retbno(),n)==0)
		{
			bk.show_book();
			flag=1;
		}
	}

	fp.close();
	if(flag==0)
		cout<<"\n\n  Book does not exist";
	cout<<"\n\n Press any key to continue...";
	getch();
}

void display_sps(char n[])
{
	colour();
	cout<<"\n\n\t\t >>STUDENT DETAILS<<"<<endl;
	uline();
	cout<<"\n";
	int flag=0;
	fp.open(STUDENT_FILE,ios::in);
	while(fp.read((char*)&st,sizeof(student)))
	{
		if((strcmpi(st.retrollno(),n)==0))
		{
			st.show_student();
			flag=1;
		}
	}

	fp.close();
	if(flag==0)
		cout<<"\n\n  Student does not exist";
	cout<<"\n\n Press any key to continue...";
	getch();
}
//**************************************************************
//            FUNCTION TO MODIFY RECORD FROM FILE
//**************************************************************

void modify_book()
{
	colour();
	char n[6];
	int found=0;
	clrscr();
	cout<<"\n\n\t\t >>MODIFY BOOK REOCORD<< "<<endl;
	uline();
	cout<<"\n\n\tEnter The Book Number of The book :\t";
	cin>>n;
	fp.open(BOOK_FILE,ios::in|ios::out);
	while(fp.read((char*)&bk,sizeof(book)) && found==0)
	{
		if(strcmpi(bk.retbno(),n)==0)
		{
			bk.show_book();
			cout<<"\n  Enter The New Details of Book"<<endl;
			cout<<"  ----- --- --- ------- -- ----"<<endl;
			bk.modify_book();
			int pos = -1 * static_cast<int>(sizeof(bk)); // Fixed warning with explicit cast
			fp.seekp(pos,ios::cur);
			fp.write((char*)&bk,sizeof(book));
			cout<<"\n\n\t Record Updated";
			found=1;
		}
	}

	fp.close();
	if(found==0)
		cout<<"\n\n  Record Not Found ";
	getch();
}

void modify_student()
{
	colour();
	char n[6];
	int found=0;
	clrscr();
	cout<<"\n\n\t\t >>MODIFY STUDENT RECORD<<"<<endl;
	uline();
	cout<<"\n\n\tEnter The Roll Number of The student :\t";
	cin>>n;
	fp.open(STUDENT_FILE,ios::in|ios::out);
	while(fp.read((char*)&st,sizeof(student)) && found==0)
	{
		if(strcmpi(st.retrollno(),n)==0)
		{
			st.show_student();
			cout<<"\n  Enter The New Details of Student"<<endl;
			cout<<"  ----- --- --- ------- -- -------"<<endl;
			st.modify_student();
			int pos = -1 * static_cast<int>(sizeof(st)); // Fixed warning with explicit cast
			fp.seekp(pos,ios::cur);
			fp.write((char*)&st,sizeof(student));
			cout<<"\n\n\t Record Updated";
			found=1;
		}
	}

	fp.close();
	if(found==0)
		cout<<"\n\n  Record Not Found ";
	getch();
}
//**************************************************************
//    	      FUNCTION TO DELETE A RECORD FROM FILE
//**************************************************************

void delete_student()
{
	colour();
	char n[6];
	int flag=0;
	clrscr();
	cout<<"\n\n\t\t >>DELETE STUDENT<<"<<endl;
	uline();
	cout<<"\n\n  Enter The Roll Number of the Student You Want To Delete :\t";
	cin>>n;
	fp.open(STUDENT_FILE,ios::in|ios::out);
	fstream fp2;
	fp2.open(TEMP_FILE,ios::out);
	fp.seekg(0,ios::beg);
	while(fp.read((char*)&st,sizeof(student)))
	{
		if(strcmpi(st.retrollno(),n)!=0)
			fp2.write((char*)&st,sizeof(student));
		else
			flag=1;
	}

	fp2.close();
	fp.close();
	remove(STUDENT_FILE.c_str());
	rename(TEMP_FILE.c_str(), STUDENT_FILE.c_str());
	if(flag==1)
		cout<<"\n\n\tRecord Deleted ..";
	else
		cout<<"\n\n  Record not found";
	getch();
}


void delete_book()
{
	colour();
	char n[6];
	clrscr();
	cout<<"\n\n\t\t >>DELETE BOOK <<"<<endl;
	cout<<"\n\n  Enter The Book Number of the Book You Want To Delete :\t";
	cin>>n;
	fp.open(BOOK_FILE,ios::in|ios::out);
	fstream fp2;
	fp2.open(TEMP_FILE,ios::out);
	fp.seekg(0,ios::beg);
	while(fp.read((char*)&bk,sizeof(book)))
	{
		if(strcmpi(bk.retbno(),n)!=0)
		{
			fp2.write((char*)&bk,sizeof(book));
		}
	}

	fp2.close();
	fp.close();
	remove(BOOK_FILE.c_str());
	rename(TEMP_FILE.c_str(), BOOK_FILE.c_str());
	cout<<"\n\n\t Record Deleted ..";
	getch();
}

//**************************************************************
//    	      FUNCTION TO DISPLAY ALL STUDENTS LIST
//**************************************************************

void display_alls()
{
	colour();
	clrscr();
	fp.open(STUDENT_FILE,ios::in);
	if(!fp)
	{
		gotoxy(25,12);
		cout<<"\n\tERROR!!! FILE COULD NOT BE OPEN ";
		getch();
		return;
	}
	gotoxy(31,2);
	cout<<">>STUDENT LIST<<"<<endl;
	gotoxy(33,3);
	cout<<"~~~~~~~ ~~~~"<<endl;
	cout<<"\n";
	cout<<" =============================================================================="<<endl;
	cout<<"  Roll no."<<setw(5)<<"|"<<setw(19)<<"Name"<<setw(18)<<"|"<<setw(21)<<"Book Issued"<<endl;
	cout<<" =============================================================================="<<endl;

	while(fp.read((char*)&st,sizeof(student)))
	{
		st.report();
	}

	fp.close();
	cout<<"\n\n Press any key to continue...\n";
	getch();
}


//**************************************************************
//    	      FUNCTION TO DISPLAY BOOKS LIST
//**************************************************************

void display_allb()
{
	colour();
	clrscr();
	fp.open(BOOK_FILE,ios::in);
	if(!fp)
	{       gotoxy(25,12);
		cout<<"ERROR!!! FILE COULD NOT BE OPEN ";
		getch();
		return;
	}
	gotoxy(31,2);
	cout<<">>Book LIST<<"<<endl;
	gotoxy(33,3);
	cout<<"~~~~ ~~~~"<<endl;
	cout<<"\n";
	cout<<" ==============================================================================\n";
	cout<<"   Book Number"<<setw(3)<<"|"<<setw(22)<<"Book Name"<<setw(13)<<"|"<<setw(19)<<"Author\n";
	cout<<" ==============================================================================\n";

	while(fp.read((char*)&bk,sizeof(book)))
	{
		bk.report();
	}
	fp.close();
	cout<<"\n\n Press any key to continue...";
	getch();
}


//*************************************************************
//            FUNCTION TO ISSUE BOOK
//*************************************************************

void book_issue()
{
	colour();
	char sn[6],bn[6];
	int found=0,flag=0;
	clrscr();
	cout<<"\n\t\t >>BOOK ISSUE<<"<<endl;
	uline();
	cout<<"\n\n\tEnter The Student's Roll Number :\t";
	cin>>sn;
	fp.open(STUDENT_FILE,ios::in|ios::out);
	fp1.open(BOOK_FILE,ios::in|ios::out);
	while(fp.read((char*)&st,sizeof(student)) && found==0)
	{
		if(strcmpi(st.retrollno(),sn)==0)
		{
		     found=1;
		     if(st.rettoken()==0)
		     {
			cout<<"\n\n\tEnter the Book Number :\t";
			cin>>bn;
			while(fp1.read((char*)&bk,sizeof(book))&& flag==0)
			{
				if(strcmpi(bk.retbno(),bn)==0)
				{
					bk.show_book();
					flag=1;
					st.addtoken();
					st.getstbno(bk.retbno());
					int pos = -1 * static_cast<int>(sizeof(st)); // Fixed warning with explicit cast
					fp.seekp(pos,ios::cur);
					fp.write((char*)&st,sizeof(student));
					cout<<"\n\n\t Book issued successfully"<<endl;
					cout<<"\n  Please Note:";
					gotoxy(3,20);
					cout<<"~~~~~~ ~~~~"<<endl;
cout<<"  Write the current date in backside of your book and";
	cout<<"  submit within 15 days fine  Rs. 1 for each day after 15 days period.";
				}
			}
			if(flag==0)
				cout<<"\n\t Book number does not exist";
			}
			else
				cout<<"\n  You have not returned the last book ";

		}
	}
	if(found==0)
	{
		cout<<"  -> Student record not exist";
		getch();
		fp.close();
		fp1.close();
		return; // Return to main menu after showing message
	}
	getch();
	fp.close();
	fp1.close();
}




//**************************************************************
//            FUNCTION TO DEPOSIT BOOK
//**************************************************************

void book_deposit()
{
    colour();
    char sn[6],bn[6];
    int found=0,flag=0,day,fine;
    clrscr();
    cout<<"\n\n\t\t >>BOOK DEPOSIT<<"<<endl;
    uline();
    cout<<"\n\n\tEnter The Student's roll number :\t";
    cin>>sn;
    fp.open(STUDENT_FILE,ios::in|ios::out);
    fp1.open(BOOK_FILE,ios::in|ios::out);
    while(fp.read((char*)&st,sizeof(student)) && found==0)
       {
	    if(strcmpi(st.retrollno(),sn)==0)
	    {
		    found=1;
		    if(st.rettoken()==1)
		    {
			while(fp1.read((char*)&bk,sizeof(book))&& flag==0)
			{
			   if(strcmpi(bk.retbno(),st.retstbno())==0)
			  {
				bk.show_book();
				flag=1;
	cout<<"\n\n\t-> Book deposited in number of days : ";
				cin>>day;
				if(day>15)
				{
				   fine=(day-15)*1;
				   cout<<"\n\n  Fine has to deposited."<<endl;
				   cout<<"\n\t-> You Have To Pay Rs."<<fine;
				}
					st.resettoken();
					int pos = -1 * static_cast<int>(sizeof(st)); // Fixed warning with explicit cast
					fp.seekp(pos,ios::cur);
					fp.write((char*)&st,sizeof(student));
					cout<<"\n\n\t-> Book deposited successfully";
			  }
			}
		  if(flag==0)
		    cout<<"\n\t-> Book Number does not exist";
		    }
		 else
		cout<<"\n\t-> No book is issued for this Student please check!!!!!";
	    }
	}
      if(found==0)
		cout<<"\n\t-> Student record not exist";
		getch();
		fp.close();
		fp1.close();
		return; // Return to main menu after showing message
}


//*************************************************************
//            LOADING FUNCTION
//*************************************************************

void load()
{
  cout.setf(ios::fixed);
  cout.setf(ios::showpoint);
  cout<<setprecision(2);
  clrscr();
  delay(500);
  gotoxy(27,13);
  // puts("LOADING"); // C function, using cout instead
  cout << "LOADING" << endl;
  delay(1000);
  for(int i=0;i<11;i++)
  {
	colour();
	clrscr();
	gotoxy(27,13);
	// puts("LOADING"); // C function, using cout instead
	cout << "LOADING" << endl;
	gotoxy(27,15);
	for(int j=0;j<i;j++)
	cout<<"ÛÛ";
	for(int x=10-(i);x>0;x--)
	cout<<"  ";
	cout<<" "<<i<<"0%";
	if(i%2==0)
	   delay(400);
	else
	   delay(150);
  }
  gotoxy(34,19);
  cout<<"COMPLETED !!";
  delay(1000);
}


//*************************************************************
//            BORDER FUNCTION
//*************************************************************

void border()
{
  clrscr();
  colour();
  int x, y; // Declared variables at the beginning for modern C++
  for(x=0;x<78;x++)
  {
	gotoxy(x,0);
	cout<<" ";
	delay(8);
  }
  for(y=0;y<24;y++)
  {
	gotoxy(0,y);
	cout<<" \n";
	delay(8);
  }
  for(x=78;x>0;x--)
  {
	gotoxy(x,24);
	cout<<" ";
	delay(13);
  }
  for(y=24;y>0;y--)
  {
	gotoxy(79,y);
	cout<<" \n";
	delay(13);
  }
}


//**************************************************************
//    	      INTRODUCTION FUNCTION
//**************************************************************

void intro()
{
	clrscr();
	load();
	colour();
	border();
	gotoxy(35,6);
	cout<<"LIBRARY";
	gotoxy(35,7);
	cout<<"^^^^^^^";
	gotoxy(33,9);
	cout<<"MANAGEMENT";
	gotoxy(33,10);
	cout<<"^^^^^^^^^^";
	gotoxy(35,12);
	cout<<"SYSTEM";
	gotoxy(35,13);
	cout<<"^^^^^^";
	gotoxy(3,18);
	cout<<"MADE BY : M NAMASIVAYAM";
	gotoxy(3,20);
	cout<<"SCHOOL  : KENDRIYA VIDHALAYA";
	gotoxy(47,22);
	cout<<"PRESS ANY KEY TO CONTINUE.....";
	getch();
}


//**************************************************************
//            FORMAT FUNCTION
//**************************************************************

void format()
{
  colour();
  clrscr();
  int ch4;
  uline();
  cout<<"\n\n  FORMAT MENU:"<<endl;
  uline();
  cout<<"\n\n\n\t01.BOOK RECORDS"<<endl;
  cout<<"\n\t02.STUDENT RECORDS"<<endl;
  cout<<"\n\t03.BACK TO MENU"<<endl;
  cout<<"\n\t04.EXIT FROM PROGRAM"<<endl;
  cout<<"\n\n  Enter your Choice (1-4) : ";
  cin>>ch4;
  switch(ch4)
  {    case 1:  clrscr();
		fp2.open(BOOK_FILE,ios::out);
		fp2<<0;
		fp2.close();
		break;
       case 2:  clrscr();
		fp3.open(STUDENT_FILE,ios::out);
		fp3<<0;
		fp3.close();
		break;
       case 3 : return;
       case 4 : exit(0);
       default: cout<<"\a";
  }
  format();
}


//**************************************************************
//            PASSWORD FUNCTION
//**************************************************************

void password()
{
  colour();
  pass:;
  int i, len;
  char pass[20]="namasu";
  cout<<"\n\n  Enter the Administrator Password :\t";
  len = strlen(pass);
  for(i=0;i<len;i++)
  { pass[i]=getch();
    cout<<"*";
  }
  if(strcmp(pass,"namasu")==0)
  { format();
  }
  else
  { char ch5;
    cout<<"\n\n\t\t!!!!! Wrong Password !!!!!"<<endl;
    cout<<"\n---------------------------------------------"<<endl;
    cout<<"\n\n Want to Re-Type Password (y/n) :\t";
    cin>>ch5;
    if(ch5=='y'||ch5=='Y')
    goto pass;
    else
    { cout<<"\n\n\t-> Program is Exiting";
      delay(800);
      exit(0);
    }
  }
}


//**************************************************************
//            STUDENT RECORD MENU FUNCTION
//**************************************************************

void stu_record()
{
  colour();
  int ch3;
  clrscr();
  uline();
  cout<<" \n  STUDENT RECORD"<<endl;
  uline();
  cout<<"\n\n\n\t01.CREATE SRUDENT RECORD"<<endl;
  cout<<"\n\t02.DISPLAY ALL STUDENTS RECORD"<<endl;
  cout<<"\n\t03.DISPLAY SPECIFIC STUDENTS RECORD"<<endl;
  cout<<"\n\t04.MODIFY STUDENTS RECORD"<<endl;
  cout<<"\n\t05.DELETE STUDENT RECORD"<<endl;
  cout<<"\n\t06.BACK TO ADMINISTRATOR MENU"<<endl;
  cout<<"\n\t07.EXIT FROM PROGRAM"<<endl;
  cout<<"\n\n  Please Enter Your Choice (1-7) : ";
  cin>>ch3;
  switch(ch3)
  {    case 1 : clrscr();
		write_student();
		break;
       case 2 : display_alls();
		break;
       case 3 : clrscr();
		char num[6];
		cout<<"\n\n  Please Enter The Admission Number :\t";
		cin>>num;
		display_sps(num);
		break;
       case 4 : modify_student();
		break;
       case 5 : delete_student();
		break;
       case 6 : return;
       case 7 : exit(0);
       default : cout<<"\a";
  }
  stu_record();
}


//*************************************************************
//            BOOK RECORD MENU FUNCTION
//*************************************************************

void book_record()
{
  colour();
  clrscr();
  int ch5;
  uline();
  cout<<"\n\n  BOOK RECORD"<<endl;
  uline();
  cout<<"\n\n\n\t01.CREATE BOOK"<<endl;
  cout<<"\n\t02.DISPLAY ALL BOOKS"<<endl;
  cout<<"\n\t03.DISPLAY SPECIFIC BOOK"<<endl;
  cout<<"\n\t04.MODIFY BOOK"<<endl;
  cout<<"\n\t05.DELETE BOOK"<<endl;
  cout<<"\n\t06.BACK TO ADMINISTRATOR MENU"<<endl;
  cout<<"\n\t07.EXIT FROM PROGRAM"<<endl;
  cout<<"\n\n  Please Enter Your Choice (1-7) : ";
  cin>>ch5;
  switch(ch5)
  {    case 1 : clrscr();
		write_book();
		break;
       case 2 : display_allb();
		break;
       case 3 : clrscr();
		char num[6];
		cout<<"\n\n Please Enter The Book Number :\t";
		cin>>num;
		display_spb(num);
		break;
       case 4 : modify_book();
		break;
       case 5 : delete_book();
		break;
       case 6 : return;
       case 7 : exit(0);
       default:cout<<"\a";
  }
  book_record();
}


//**************************************************************
//            ADMINISTRATOR MENU FUNCTION
//**************************************************************

void admin_menu()
{
  colour();
  clrscr();
  int ch2;
  uline();
  cout<<"\n\n  ADMINISTRATOR MENU"<<endl;
  uline();
  cout<<"\n\n\n\t01.STUDENT RECORD"<<endl;
  cout<<"\n\t02.BOOK RECORD"<<endl;
  cout<<"\n\t03.FORMAT SYSTEM"<<endl;
  cout<<"\n\t04.BACK TO MAIN MENU"<<endl;
  cout<<"\n\t05.EXIT FROM PROGRAM"<<endl;
  cout<<"\n\n  Please Enter Your Choice (1-5) : ";
  cin>>ch2;
  switch(ch2)
  {
    case 1 : clrscr();
	     stu_record();
	     break;
    case 2 : clrscr();
	     book_record();
	     break; // Added missing break statement
    case 3 : clrscr();
	     password();
	     break;
    case 4 : return;
    case 5 : exit(0);
    default : cout<<"\a";
  }
  admin_menu();
}





//**************************************************************
//    	      THE MAIN FUNCTION OF PROGRAM
//**************************************************************

int main() // Changed from void main() to int main() for modern C++
{
  initializeDataDirectory();
  char ch;
  intro();
  do
  {
	clrscr();
	colour();
	uline();
	gotoxy(3,3);
	cout<<"MAIN MENU"<<endl;
	uline();
	cout<<"\n\n\n\t01. BOOK ISSUE"<<endl;
	cout<<"\n\t02. BOOK DEPOSIT"<<endl;
	cout<<"\n\t03. ADMINISTRATOR MENU"<<endl;
	cout<<"\n\t04. EXIT"<<endl;
	cout<<"\n\n  Please Select Your Option (1-4) : ";
	ch=getche();
	switch(ch)
	{
		case '1':clrscr();
			 book_issue();
			 break;
		case '2':book_deposit();
			 break;
		case '3':admin_menu();
			 break;
		case '4':exit(0);
		default :cout<<"\a";
	}
  }while(ch!=4);
  
  return 0; // Added return statement for int main()
}


//**************************************************************
//    			END OF PROJECT
//**************************************************************