#include<iostream>
#include<string.h>
using namespace std;

struct books {
    string bname;
    int bookid;
    int stutook;
    int quantity;
    string dateofpln;
    string bookwriter;
    string purchasedate;

    books *right;
    books *left;
};

struct student {
    string sname;
    int stuid;
    string dept;
    string year;
    int booktooken;  // book id
    int numofbooktooken;
    int maxbookcantake;
    string dateoftaken;

    student *right;
    student *left;
};

student *rootnodes = NULL;
books *rootnodeb = NULL;

student maxx;

void registerbook() {
    books *insnodeptr;
    insnodeptr = new books;

    cout << "Enter book name: ";
    cin >> insnodeptr->bname;
    cout << "Enter book unique number: ";
    cin >> insnodeptr->bookid;

    // Ensure unique bookid
    books *temp = rootnodeb;
    while (temp != NULL) {
        if (temp->bookid == insnodeptr->bookid) {
            cout << "Book ID already exists. Please enter a different Book ID: ";
            cin >> insnodeptr->bookid;
            temp = rootnodeb;  // Reset the search after getting a new ID
        } else if (temp->bookid > insnodeptr->bookid)
            temp = temp->left;
        else
            temp = temp->right;
    }

    cout << "Enter book quantity / how much book you have: ";
    cin >> insnodeptr->quantity;
    cout << "Enter publication date of the book: ";
    cin >> insnodeptr->dateofpln;
    cout << "Enter writer of the book: ";
    cin >> insnodeptr->bookwriter;
    cout << "Enter purchase date of the book: ";
    cin >> insnodeptr->purchasedate;
    insnodeptr->stutook = 0;
    insnodeptr->left = NULL;
    insnodeptr->right = NULL;

    if (rootnodeb == NULL)
        rootnodeb = insnodeptr;
    else {
        books *np = rootnodeb;
        int inserted = 0;
        while (inserted == 0) {
            if (np->bookid > insnodeptr->bookid) {
                if (np->left == NULL) {
                    np->left = insnodeptr;
                    inserted = 1;
                    cout<<"Book is successfully registered !"<<endl;
                } else
                    np = np->left;
            } else {
                if (np->right == NULL) {
                    np->right = insnodeptr;
                    inserted = 1;
                    cout<<"Book is successfully registered !"<<endl;
                } else
                    np = np->right;
            }
        }
    }
    
    cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
}

void registerstudent() {
    student *insnodeptr;
    insnodeptr = new student;

    cout << "Enter student name: ";
    cin >> insnodeptr->sname;
    cout << "Enter student unique number: ";
    cin >> insnodeptr->stuid;

    // Ensure unique student ID
    student *temp = rootnodes;
    while (temp != NULL) {
        if (temp->stuid == insnodeptr->stuid) {
            cout << "Student ID already exists. Please enter a different Student ID: ";
            cin >> insnodeptr->stuid;
            temp = rootnodes;  // Reset the search after getting a new ID
        } else if (temp->stuid > insnodeptr->stuid)
            temp = temp->left;
        else
            temp = temp->right;
    }

    cout << "Enter department of the student: ";
    cin >> insnodeptr->dept;
    cout << "Enter year of the student: ";
    cin >> insnodeptr->year;
    insnodeptr->numofbooktooken =0;
    insnodeptr->maxbookcantake = 1;
    insnodeptr->booktooken=NULL;
    insnodeptr->left = NULL;
    insnodeptr->right = NULL;

    if (rootnodes == NULL)
        rootnodes = insnodeptr;
    else {
        student *np = rootnodes;
        int inserted = 0;
        while (inserted == 0) {
            if (np->stuid > insnodeptr->stuid) {
                if (np->left == NULL) {
                    np->left = insnodeptr;
                    inserted = 1;
                    cout<<"Student is successfully registered !"<<endl;
                } else
                    np = np->left;
            } else {
                if (np->right == NULL) {
                    np->right = insnodeptr;
                    inserted = 1;
                    cout<<"Student is successfully registered !"<<endl;
                } else
                    np = np->right;
            }
        }
    }
    cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
}
void updatebook(books *temp, int id) {
    if (temp == NULL) {
        cout << "Book not found." << endl;
        return;
    }
    if (temp->bookid == id) {
        string newname;
        int newID;
        cout << "Enter book name: ";
        cin >> temp->bname;
        cout << "Enter new book ID: ";
        cin >> newID;
        // Ensure unique book ID if changed
        if (newID != id) {
            books *check = rootnodeb;
            while (check != NULL) {
                if (check->bookid == newID) {
                    cout << "Book ID already exists. Please enter a different Book ID: ";
                    cin >> newID;
                    check = rootnodeb; // Restart check
                } else if (check->bookid > newID)
                    check = check->left;
                else
                    check = check->right;
            }
        }
        temp->bookid = newID;
        cout << "Enter book quantity: ";
        cin >> temp->quantity;
        cout << "Enter publication date: ";
        cin >> temp->dateofpln;
        cout << "Enter writer name: ";
        cin >> temp->bookwriter;
        cout << "Enter purchase date: ";
        cin >> temp->purchasedate;
        cout << "Book updated successfully!" << endl;
    } else if (id < temp->bookid) {
        updatebook(temp->left, id);
    } else {
        updatebook(temp->right, id);
    }
    cout << "___________________________________________________________________________________________________" << endl << endl;
    cout<<endl<<endl;
}


void updatestudent(student *temp, int id) {
    if (temp == NULL) {
        cout << "Student not found." << endl;
        return;
    }
    if (temp->stuid == id) {
        int newID;
        cout << "Enter student name: ";
        cin >> temp->sname;
        cout << "Enter new student ID: ";
        cin >> newID;
        // Ensure unique ID if changed
        if (newID != id) {
            student *check = rootnodes;
            while (check != NULL) {
                if (check->stuid == newID) {
                    cout << "Student ID already exists. Enter a different one: ";
                    cin >> newID;
                    check = rootnodes; // restart
                } else if (check->stuid > newID)
                    check = check->left;
                else
                    check = check->right;
            }
        }
        temp->stuid = newID;
        cout << "Enter department: ";
        cin >> temp->dept;
        cout << "Enter year: ";
        cin >> temp->year;
        cout << "Student updated successfully!" << endl;
    } else if (id < temp->stuid) {
        updatestudent(temp->left, id);
    } else {
        updatestudent(temp->right, id);
    }
    cout << "___________________________________________________________________________________________________" << endl << endl;
    cout<<endl<<endl;
}


//case 2
student* findStudent(student* st, int id) {
	
    if (st == NULL) return NULL;
    if (st->stuid == id) return st;
    if (id < st->stuid) return findStudent(st->left, id);
    return findStudent(st->right, id);
}

books* findBook(books* bk, int id) {
    if (bk == NULL) return NULL;
    if (bk->bookid == id) return bk;
    if (id < bk->bookid) return findBook(bk->left, id);
    return findBook(bk->right, id);
}

void lendBook(student* stRoot, books* bkRoot) {
	cout<<endl<<endl;
    int studentId, bookId;
    cout << "Enter student ID: ";
    cin >> studentId;
    cout << "Enter book ID: ";
    cin >> bookId;

    student* st = findStudent(stRoot, studentId);
    books* bk = findBook(bkRoot, bookId);

    if (st == NULL) {
        cout << "No student registered with this ID.\n";
        cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
        return;
    }
    if (bk == NULL) {
        cout << "No book registered with this ID.\n";
        cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
        return;
    }

    if (st->numofbooktooken >= st->maxbookcantake) {
        cout << "Student reached the borrowing limit. Return a book to borrow another.\n";
        cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
        return;
    }

    if (bk->quantity == 0) {
        cout << "No copies of the book available.\n";
        cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
        return;
    }

    // Proceed to lend the book
    st->booktooken = bk->bookid;
    st->numofbooktooken++;
    cout << "Enter date of book taken: ";
    cin >> st->dateoftaken;

    bk->stutook = st->stuid;
    bk->quantity--;

    cout << "Book successfully lent to student.\n";
    cout<<"___________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
}

//case 3
books* searchbookkk(books* bo, int id)
{
    if (bo == NULL) {
        return NULL;  // Book not found
    }

    if (bo->bookid == id) {
        return bo;
    } else if (bo->bookid > id) {
        return searchbookkk(bo->left, id);  // RETURN the result
    } else {
        return searchbookkk(bo->right, id);
    }
}


student* searchstudentt(student* stud, int i)
{
    if (stud == NULL) {
        return NULL;  // Student not found
    }

    if (stud->stuid == i) {
        return stud;
    } else if (stud->stuid > i) {
        return searchstudentt(stud->left, i);
    } else {
        return searchstudentt(stud->right, i);
    }
}

//case4 1
void checkavailablityofbook(books *b, int x)
{
    if (b == NULL) {
        cout << "Book not found. It may not be registered yet." << endl;
        cout<<"___________________________________________________________________________________________________"<<endl;
        cout<<endl<<endl;
        return;
    }

    if (b->bookid == x) {
        if (b->quantity != 0)
		{
            cout << "Yes, the book is available to lend." << endl;
            cout<<"___________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			}
        else
		{
            cout << "The book exists but is currently not available (all copies are taken)." << endl;
            cout<<"___________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			}
        return;
    }

    if (x < b->bookid)
        checkavailablityofbook(b->left, x);
    else
        checkavailablityofbook(b->right, x);
}


//case4 2
void checkavailablityofstud(student *c, int y)
{
    if (c == NULL) {
        cout << "No student registered by this number." << endl;
        cout<<"___________________________________________________________________________________________________"<<endl;
        cout<<endl<<endl;
        return;
    }

    if (c->stuid == y) {
        c->maxbookcantake = 1;
        if (c->booktooken < c->maxbookcantake) {
            cout << "Yes, student is eligible to borrow a book." << endl;
            cout<<"___________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
        } else {
            cout << "Student has reached the borrowing limit." << endl;
            cout<<"___________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
        }
        return;
    }

    if (y < c->stuid)
        checkavailablityofstud(c->left, y);
    else
        checkavailablityofstud(c->right, y);
}


//case5 1
void searchbook(books *bo,int id)
{
  if (bo==NULL)
  cout<<"BOOK NOT FOUND !!!"<<endl;
  else if(bo->bookid==id)
  {
  	 cout<<"_________________________________________________________________________________________________"<<endl;
     cout<<bo->bname<<"           "<<bo->bookid<<"            "<<bo->quantity<<"             "<<bo->dateofpln<<"           "<<bo->bookwriter<<"           "<<bo->purchasedate<<endl;
     cout<<"_________________________________________________________________________________________________"<<endl;
  }
  else if(bo->bookid>id)
  searchbook(bo->left,id);
  else
  searchbook(bo->right,id);
}
//case5 2
void searchstudent(student *stud,int i)
{
  if (stud==NULL)
  cout<<"STUDENT NOT FOUND !!!"<<endl;
  else if(stud->stuid==i)
  {
  	 cout<<"_________________________________________________________________________________________________"<<endl;
     cout<<stud->sname<<"           "<<stud->stuid<<"            "<<stud->dept<<"             "<<stud->year<<"           "<<stud->booktooken<<"           "<<stud->dateoftaken<<endl; 
     cout<<"_________________________________________________________________________________________________"<<endl<<endl;
  }
  else if(stud->stuid>i)
  searchstudent(stud->left,i);
  else
  searchstudent(stud->right,i);
}


//case6 1
void inorderbook(books *node)
{
	if(node!=NULL)
	{
		inorderbook(node->left);
  	        cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<node->bname<<"           "<<node->bookid<<"            "<<node->quantity<<"             "<<node->dateofpln<<"           "<<node->bookwriter<<"           "<<node->purchasedate<<endl;    
        inorderbook(node->right);
	}	
}
//case6 2
void inorderstud(student *studen)
{
	if(studen!=NULL)
	{
		inorderstud(studen->left);
      	cout<<"_________________________________________________________________________________________________"<<endl;
        cout<<studen->sname<<"           "<<studen->stuid<<"            "<<studen->dept<<"             "<<studen->year<<"           "<<studen->booktooken<<"           "<<studen->dateoftaken<<endl;
        inorderstud(studen->right);
	}
}
//case6 3
void inordertakenbook(books *node)
{
	if(node!=NULL)
	{
		inorderbook(node->left);
		if(node->stutook!=0)
		{	
  	       cout<<"_________________________________________________________________________________________________"<<endl;
           cout<<node->bname<<"           "<<node->bookid<<"            "<<node->quantity<<"             "<<node->dateofpln<<"           "<<node->bookwriter<<"           "<<node->purchasedate<<endl;
		}  
        inorderbook(node->right);
	}
}
//case6 4
void inordertakenstud(student *studen)
{
	
	if(studen!=NULL)
	{
		inordertakenstud(studen->left);
		
		if(studen->numofbooktooken !=0 )
		{
		    cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<studen->sname<<"           "<<studen->stuid<<"            "<<studen->dept<<"             "<<studen->year<<"           "<<studen->booktooken<<"           "<<studen->dateoftaken<<endl;
		}
        inordertakenstud(studen->right);
	}
}
//case6 5
void inorders(student *studen,int y)
{
	if(studen!=NULL)
	{
		inorders(studen->left,y);
		
		if(studen->booktooken==y)
		{
			cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<studen->sname<<"           "<<studen->stuid<<"            "<<studen->dept<<"             "<<studen->year<<endl;            
		}
        inorders(studen->right,y);
	}
}

//case7 1
books* deletebst(books* rnp, int k) {
    if (rnp == NULL) {
        cout << "Book not found!" << endl;
        cout<<"_________________________________________________________________________________________________"<<endl;
        cout<<endl<<endl;
		return NULL;
    }

    if (k < rnp->bookid) {
        rnp->left = deletebst(rnp->left, k);
    } else if (k > rnp->bookid) {
        rnp->right = deletebst(rnp->right, k);
    } else {
        // Node found
        // Case 1: No child
        if (rnp->left == NULL && rnp->right == NULL) {
            delete rnp;
            cout<<"succefully deleted !!!"<<endl;
            cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			return NULL;
        }
        // Case 2: One child
        else if (rnp->left == NULL) {
            books* temp = rnp->right;
            delete rnp;
            cout<<"succefully deleted !!!"<<endl;
            cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			return temp;
        } else if (rnp->right == NULL) {
            books* temp = rnp->left;
            delete rnp;
            cout<<"succefully deleted !!!"<<endl;
            cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			return temp;
        }
        // Case 3: Two children
        else {
            // Find the in-order predecessor (max in left subtree)
            books* pred = rnp->left;
            while (pred->right != NULL) {
                pred = pred->right;
            }
            // Copy data
            rnp->bookid = pred->bookid;
            rnp->quantity = pred->quantity;
            rnp->stutook = pred->stutook;
            // Delete the predecessor
            rnp->left = deletebst(rnp->left, pred->bookid);
        }
    }
	return rnp;
}

//case7 2
student* deletebstt(student* rnp, int l) {
    if (rnp == NULL) {
        cout << "Student not found !!!" << endl;
        cout<<"_________________________________________________________________________________________________"<<endl;
        cout<<endl<<endl;
		return NULL;
    }

    if (l < rnp->stuid) {
        rnp->left = deletebstt(rnp->left, l);
    } else if (l > rnp->stuid) {
        rnp->right = deletebstt(rnp->right, l);
    } else {

        if (rnp->left == NULL && rnp->right == NULL) {
            delete rnp;
            cout<<"succefully deleted !!!"<<endl;
            cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			return NULL;
        }
        else if (rnp->left == NULL || rnp->right == NULL) {
            student* child = (rnp->left != NULL) ? rnp->left : rnp->right;
            delete rnp;
            cout<<"succefully deleted"<<endl;
            cout<<"_________________________________________________________________________________________________"<<endl;
            cout<<endl<<endl;
			return child;
        }
        else {
            student* succ = rnp->right;
            while (succ->left != NULL)
                succ = succ->left;
            rnp->stuid = succ->stuid;
            rnp->sname = succ->sname;
            rnp->dept = succ->dept;
            rnp->year = succ->year;
            rnp->numofbooktooken = succ->numofbooktooken;
            rnp->booktooken = succ->booktooken;
            rnp->maxbookcantake = succ->maxbookcantake;
            rnp->dateoftaken = succ->dateoftaken;

            // Delete the successor
            rnp->right = deletebstt(rnp->right, succ->stuid);
        }
    }
    return rnp;
}



int main() {
    maxx.maxbookcantake = 1;
    cout<<"                                            WELCOME TO"<<endl;
    cout<<"                                        HAWASSSA UNIVERSITY       "<<endl;
    cout<<"                                 STUDENT LIBRARY MANAGMENT SYSTEM"<<endl;
    cout<<"_________________________________________________________________________________________________"<<endl;
    cout<<endl<<endl;
     int c;
     
    do {
        cout<<"1. To register or update books or student" << endl;
        cout<<"2. To lend books" << endl;
        cout<<"3. To return books" << endl;
        cout<<"4. To check availability of books to lend or student to borrow" << endl;
        cout<<"5. To search book or student" << endl;
        cout<<"6. To display information" << endl;
        cout<<"7. Delete student or book" << endl;
        cout<<"8. Exit"<<endl;
        cout<<"Enter your choice :";
        cin>>c;
        cout<<"_________________________________________________________________________________________________"<<endl;
        cout<<endl<<endl;
        switch (c) {
            case 1:
                int f;
                cout<<"1. To register books" << endl;
                cout<<"2. To register student" << endl;
                cout<<"3. To update books" << endl;
                cout<<"4. To update students" << endl;
                cout<<"!! enter any number to exit"<<endl;
                cout<<"enter your choice :";
                cin>>f;
                cout<<"_________________________________________________________________________________________________"<<endl<<endl<<endl;
                if (f == 1)
                    registerbook();
                else if (f == 2)
                    registerstudent();
                else if (f == 3) {
                    int id;
                    cout << "Enter a book unique number to update it: ";
                    cin >> id;
                    updatebook(rootnodeb, id);
                } else if (f == 4) {
                    int id;
                    cout << "Enter your student unique number to update: ";
                    cin >> id;
                    updatestudent(rootnodes, id);
                } else {
                    cout << "Enter proper option" << endl;
                    cout<<endl<<endl;
                }
                break;

            case 2:
                lendBook(rootnodes, rootnodeb);
                break;

            case 3:
		      	{
                    int xy, yy; 
                    cout << "Enter a book unique number: ";
                    cin >> xy;
                      books *to = searchbookkk(rootnodeb, xy); 

                if (to == NULL)
				 {
                  cout << "Book not found.\n";
                  cout<<"___________________________________________________________________________________________________"<<endl;
                  cout<<endl<<endl;
                   break;
                  }

                      cout << "Enter a student unique number: ";
                      cin >> yy;
                      student *stt = searchstudentt(rootnodes, yy); 

                     if (stt == NULL) {
                      cout << "Student not found.\n";
                      cout<<"___________________________________________________________________________________________________"<<endl;
                      cout<<endl<<endl;
                       break;
                          }

                       if (to->stutook != yy || stt->booktooken != xy) {
                     cout << "NOT MATCHED: The book and student do not match for return.\n";
                     cout<<"___________________________________________________________________________________________________"<<endl;
                     cout<<endl<<endl;
                    } else {
                     to->stutook = 0;           
                     stt->booktooken = 0; 
                     to->quantity += 1;         
                     stt->numofbooktooken -= 1; 
                     cout << "Book successfully returned.\n";
                     cout<<"___________________________________________________________________________________________________"<<endl;
                     cout<<endl<<endl;
                     	}
                     break;
                         }


            case 4:
            	int d;
            	cout<<"1. for book"<<endl;
            	cout<<"2. for student"<<endl;
            	cout<<"!!  enter any nnumber to exit"<<endl;
            	cout<<"enter your choice :";
            	cin>>d;
            	cout<<"_________________________________________________________________________________________________"<<endl<<endl<<endl;
                int bookID;
                int sid;
                if(d==1)
				{
					cout << "Enter book ID to check: ";
                    cin >> bookID;
                    checkavailablityofbook(rootnodeb, bookID);
				}
				else if(d==2)
				{
					cout << "Enter student ID: ";
                    cin >> sid;
                    checkavailablityofstud(rootnodes, sid);
				}
				else 
				{
					
					cout<<"INVALID CHOICE"<<endl;
			      	cout<<endl<<endl;
				}
                break;

            case 5:
                int g;
                cout<<"1. to search a book"<<endl;
                cout<<"2. to search student "<<endl;
                cout<<"!! enter any number to exit"<<endl;
                cout<<"enter your choice :";
                cin>>g;
                cout<<"_________________________________________________________________________________________________"<<endl<<endl<<endl;
                if(g==1)
	              {
	             	int id;
	  	            cout<<"enter a book unique number :";
	  	            cin>>id;
	  	            cout<<"_________________________________________________________________________________________________"<<endl;
	  	            cout<<"name           id          quantity             pubdate            author            purdate"<<endl;
                   searchbook(rootnodeb,id);
					cout<<endl<<endl;
	              }
                else if(g==2)
	              {
	             	int i;
	             	cout<<"enter a student unique number :";
	            	cin>>i;
	            	cout<<"_________________________________________________________________________________________________"<<endl;
	            	cout<<"name           id          dep             year            booktaken            taken_date"<<endl;
            	    searchstudent(rootnodes,i);
			   	    cout<<endl<<endl;
              	  }
       
                else
                   cout<<"choice is not valid"<<endl;
                break;

            case 6:
                int k;
               cout<<"1. to display all registerd book "<<endl;
               cout<<"2. to display all registerd student"<<endl;
               cout<<"3. to display all taken books"<<endl;
               cout<<"4. display information of all students who tooks book"<<endl;
               cout<<"5. display information of a book taken by different student"<<endl;
               cout<<"!! enter any number to exit"<<endl;
               cout<<"enter your choice :";
               cin>>k;
               cout<<"_________________________________________________________________________________________________"<<endl<<endl<<endl;
               if(k==1)
			   {
			   	cout<<"_________________________________________________________________________________________________"<<endl;
			   	cout<<"name           id          quantity             pubdate            author            purdate"<<endl;
				   inorderbook(rootnodeb);
				  cout<<"___________________________________________________________________________________________________"<<endl;
				   cout<<endl<<endl<<endl;
			   }  
                else if(k==2)
	           {
			  	cout<<"__________________________________________________________________________________________________"<<endl;
			  	cout<<"name           id          dep             year            booktaken            taken_date"<<endl;
				  inorderstud(rootnodes);
				  cout<<"___________________________________________________________________________________________________"<<endl;
				  cout<<endl<<endl<<endl;
			   } 
                else if(k==3)
		   	{
			  	cout<<"___________________________________________________________________________________________________"<<endl;
			  	cout<<"name           id          quantity             pubdate            author            purdate"<<endl;
			   inordertakenbook(rootnodeb);
			  cout<<"___________________________________________________________________________________________________"<<endl;
			   cout<<endl<<endl<<endl;
			   }
               else if (k==4)
			   {
			  	cout<<"___________________________________________________________________________________________________"<<endl;
			  	cout<<"name           id          dep             year            booktaken            taken_date"<<endl;
			    inordertakenstud(rootnodes);
			    cout<<"___________________________________________________________________________________________________"<<endl;
			    cout<<endl<<endl<<endl;
			   }  	
              else if(k==5)
			  {
			  	int z;
			  	cout<<"enter a unique number of a book :";
			  	cin>>z;
			  	cout<<"____________________________________________________________________________________________________"<<endl;
		 		cout<<"name           id          dep             year            "<<endl;
			   	inorders(rootnodes,z);
			   	cout<<"___________________________________________________________________________________________________"<<endl;
				   cout<<endl<<endl<<endl;
			    }
                else 
                  cout<<"wrong choice !!!"<<endl;
                break;

            case 7:
               int n;
               cout<<"1. To delete a book"<<endl;
               cout<<"2. To delete a student"<<endl;
               cout<<"!! enter any number to exit"<<endl;
               cout<<"enter your choice :";
               cin>>n;
               cout<<"_________________________________________________________________________________________________"<<endl<<endl<<endl;
               if (n == 1) 
			   {
                  int delid;
                  cout << "Enter book ID to delete: ";
                  cin >> delid;
                  rootnodeb = deletebst(rootnodeb, delid);
                }
				 else if (n == 2) 
				 {
                   int sid;
                   cout << "Enter student ID to delete: ";
                   cin >> sid;
                   rootnodes = deletebstt(rootnodes, sid);
                  }
                break;
            case 8:
            	break;
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    } while (true&&c!=8);
    return 0;
}