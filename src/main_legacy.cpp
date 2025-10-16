// main_legacy.cpp
// Legacy version of the Library Management System
// Originally written with Turbo C++ IDE
// Retained for reference and historical purposes

//**************************************************************
//                HEADER FILE USED IN PROJECT
//**************************************************************

#include<iostream.h>
#include<fstream.h>
#include<process.h>
#include<iomanip.h>
#include<string.h>
#include<conio.h>
#include<stdio.h>
#include<dos.h>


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
		gets(bno);
		cout<<"\n\t Enter The Name of The Book :\t";
		gets(bname);
		cout<<"\n\t Enter The Author's Name    :\t";
		gets(aname);
		cout<<"\n\n\t -> Book Created";
	}

	void show_book()
	{
		cout<<"\n\t Book Number   :\t";
		puts(bno);
		cout<<"\n\t Book Name     :\t";
		puts(bname);
		cout<<"\n\t Author Name   :\t";
		puts(aname);
		uline();
	}

	void modify_book()
	{
		uline();
		cout<<"\n\t Book Number                  :\t";
		cout<<bno;
		cout<<"\n\t Modify Book Name             :\t";
		gets(bname);
		cout<<"\n\t Modify Author's Name of Book :\t";
		gets(aname);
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
		gets(rollno);
		cout<<"\n Enter The Name of The Student :\t";
		gets(name);
		token=0;
		stbno[0]='/0';
		cout<<"\n\n Student Record Created....."<<endl;
	}

	void show_student()
	{
		cout<<"\n\t  Roll Number           :\t";
		puts(rollno);
		cout<<"\n\t  Student Name          :\t";
		puts(name);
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
		gets(rollno);
		cout<<"\n\tModify Student Name :\t";
		gets(name);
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
	fp.open("book.dat",ios::out|ios::app);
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
	fp.open("student.dat",ios::out|ios::app);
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
	fp.open("book.dat",ios::in);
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
	getch();
}

void display_sps(char n[])
{
	colour();
	cout<<"\n\n\t\t >>STUDENT DETAILS<<"<<endl;
	uline();
	cout<<"\n";
	int flag=0;
	fp.open("student.dat",ios::in);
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
	fp.open("book.dat",ios::in|ios::out);
	while(fp.read((char*)&bk,sizeof(book)) && found==0)
	{
		if(strcmpi(bk.retbno(),n)==0)
		{
			bk.show_book();
			cout<<"\n  Enter The New Details of Book"<<endl;
			cout<<"  ----- --- --- ------- -- ----"<<endl;
			bk.modify_book();
			int pos=-1*sizeof(bk);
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
	fp.open("student.dat",ios::in|ios::out);
	while(fp.read((char*)&st,sizeof(student)) && found==0)
	{
		if(strcmpi(st.retrollno(),n)==0)
		{
			st.show_student();
			cout<<"\n  Enter The New Details of Student"<<endl;
			cout<<"  ----- --- --- ------- -- -------"<<endl;
			st.modify_student();
			int pos=-1*sizeof(st);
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
	fp.open("student.dat",ios::in|ios::out);
	fstream fp2;
	fp2.open("Temp.dat",ios::out);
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
	remove("student.dat");
	rename("Temp.dat","student.dat");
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
	fp.open("book.dat",ios::in|ios::out);
	fstream fp2;
	fp2.open("Temp.dat",ios::out);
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
	remove("book.dat");
	rename("Temp.dat","book.dat");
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
	fp.open("student.dat",ios::in);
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
	getch();
}


//**************************************************************
//    	      FUNCTION TO DISPLAY BOOKS LIST
//**************************************************************

void display_allb()
{
	colour();
	clrscr();
	fp.open("book.dat",ios::in);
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
	fp.open("student.dat",ios::in|ios::out);
	fp1.open("book.dat",ios::in|ios::out);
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
					int pos=-1*sizeof(st);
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
		cout<<"  -> Student record not exist";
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
    fp.open("student.dat",ios::in|ios::out);
    fp1.open("book.dat",ios::in|ios::out);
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
					int pos=-1*sizeof(st);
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
  puts("LOADING");
  delay(1000);
  for(int i=0;i<11;i++)
  {
	colour();
	clrscr();
	gotoxy(27,13);
	puts("LOADING");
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
  for(int x=0;x<78;x++)
  {
	gotoxy(x,0);
	cout<<" ";
	delay(8);
  }
  for(int y=0;y<24;y++)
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
		fp2.open("book.dat",ios::out);
		fp2<<0;
		fp2.close();
		break;
       case 2:  clrscr();
		fp3.open("student.dat",ios::out);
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

void main()
{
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
}


//**************************************************************
//    			END OF PROJECT
//**************************************************************