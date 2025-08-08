#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include"Helper.h"
using namespace std;


class Page;
class User;
class Date;
class Memory;
class Comment;

//----------------------------------------------------------------------------------------------------------------------------
//                                       DATE CLASS BLUEPRINT PLUS DEFINITIONS
//----------------------------------------------------------------------------------------------------------------------------

class Date {
private:
    int date;
    int month;
    int year;

public:
    static Date CurrentDate;
    Date(int d = 0, int m = 0, int y = 0)
    {
        date = d;
        month = m;
        year = y;

    }

    void SetDate(ifstream& fin)
    {
        int temp[3];

        for (int i = 0; i < 3; i++)
        {
            fin >> temp[i];
        }

        date = temp[0];
        month = temp[1];
        year = temp[2];

    }
    void Print()
    {
        cout <<"("<< date << "/" << month << "/" << year<<")" << endl;
    }

    void SetDateToCurrentDate()
    {
        date = CurrentDate.date;
        month = CurrentDate.month;
        year = CurrentDate.year;
    }
    static void SetCurrentDate(Date& _date)
    {
        CurrentDate.date = _date.date;
        CurrentDate.month = _date.month;
        CurrentDate.year = _date.year;
    }

    bool GreaterDiff()
    {
        if (CurrentDate.date - date <4 && CurrentDate.month==month && CurrentDate.year==year)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
    bool CompareDateWithCurrentDate()
    {
        if (CurrentDate.year == year && CurrentDate.month == month && ( CurrentDate.date-date < 2))
            return true;
        else
            return false;
    }

    int DifferenceIsYears()
    {
        if (CurrentDate.date == date && CurrentDate.month == month)
        {
            return CurrentDate.year - year;
        }
        else
            return 0;
    }

    int DifferenceIndays()
    {
        
        return CurrentDate.date - date;
    }

    bool isBeforeCurrentDate()
    {
        if (year <= CurrentDate.year)
            return true;
        else
            return false;

    }
};

Date Date::CurrentDate;

class Object;
class Post;
class PostContent;

//------------------------------------------------------------------------------------------------------------
//                                        COMMENT CLASS BLUEPRINT
//-------------------------------------------------------------------------------------------------------------
class Comment {
private:
    Object* commentedBy;
    char* text;
    char* commentID;
    static int TotalComments;
public:
    Comment()
    {
        commentedBy = 0;
        text = 0;
        commentID = 0;
    }
    Comment(Object*&,const char*);
    static void SetTotalComments(int);
    void SetValues(char*, Object*&,const char*);
    void PrintComment();
    ~Comment();
};

int Comment::TotalComments = 0;


//------------------------------------------------------------------------------------------------------------
//                                        POST CLASS BLUEPRINT
//-------------------------------------------------------------------------------------------------------------
class Post {
private:
    char* postID;
    char* text;
    Object* sharedBy;
    Object** likedBy;
    Date sharedDate;
    int likesOnPost;
    Comment** comments;
    int totalComments;
    PostContent* content;
    static int totalPosts;

public:
    Post():sharedDate()
    {
        postID = 0;
        text = 0;
        sharedBy = 0;
        likedBy = 0;
        likesOnPost = 0;
        comments = 0;
        totalComments = 0;
        content = 0;
    }

    bool IDMatch(const char* id)
    {
        if (strcmp(id, postID) == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Date GetDate()
    {
        return sharedDate;
    }

    bool IsSharedBeforeCurrentDate()
    {
        if (sharedDate.isBeforeCurrentDate())
            return true;
        else
            return false;
    }
    void ReadDataFromFile(ifstream&);
    void SetSharedBy(Object*&);
    void AddtoLikedBy(Object*&);
    virtual void PrintPost();
    void PrintSharedBy();
    void ViewLikedBy();
    void AddComment(Comment*&);
    int YearDifference();
    void AddContent(PostContent*);
    Post(Object*& user, const char* text);
    virtual ~Post();
    virtual void PrintMemory() {};
    virtual bool IsMemory() { return false; }
    void PrintText();
    void PrintasMemory();

   

};

int Post::totalPosts = 0;

//------------------------------------------------------------------------------------------------------------
//                                        OBJECT CLASS BLUEPRINT PLUS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------

class Object {
private:
    char* ID;
protected:
    Post** Timeline;
    int posts;
public:
    Object()
    {
        posts = 0;
        ID = nullptr;
        Timeline = nullptr;
    }
   virtual ~Object()
   {
       cout << "D obj called: " << endl;
       if (ID)
       {
           delete[] ID;
           ID = 0;
       }

       if (Timeline)
       {
           for (int i = 0; i < posts; i++)
           {
               delete[]Timeline[i];
           }
           delete[]Timeline;
           Timeline = 0;
       }

    } // Destructor to release dynamically allocated memory

    void SetID(const char* id)
    {
        if (ID) delete[] ID; // Release previously allocated memory if ID is not nullptr
        ID = Helper::GetStringFromBuffer(id);
    }

    char* GetID()
    {
        return ID;
    }

    void AddToTimeline(Post* ptr)
    {

        int i = 0;
        if (Timeline == 0)
        {
            Timeline = new Post * [10];
            Timeline[0] = ptr;
            posts++;

        }
        else
        {
            Timeline[posts] = ptr;
            posts++;
        }

    }

    void ViewObjectsTimeline()
    {
        int postFound = 0;
        this->PrintName();
        cout << " -  TimeLine" << endl << endl;

        for (int i = 0; i < posts; i++)
        {

            if (Timeline[i]->IsSharedBeforeCurrentDate())
            {
                postFound++;
                Timeline[i]->PrintPost();
            }
            
        }

        if (postFound == 0)
        {
            cout << "Timeline has no Post yet." << endl;
        }
    }
   
    bool PostBelongsToCurrentUser(Post*& ptr)
    {
        for (int i = 0; i < posts; i++)
        {
            if (Timeline[i] == ptr)
                return true;
        }
        return false;
    }
    virtual void ViewMemory() = 0;
    virtual void Run() = 0;
    virtual void PrintInfo() = 0;
    virtual void PrintName() = 0;
    virtual void ViewHome() = 0;

};

// ------------------------------------------------------------------------------------------------------------
//                                        POSTCONTENT CLASS BLUEPRINT ONLY
//-------------------------------------------------------------------------------------------------------------

class PostContent {

public:
    virtual void ReadDataFromFile(ifstream& fin) = 0;
    virtual void PrintContent() = 0;
    virtual ~PostContent() {}

};

//------------------------------------------------------------------------------------------------------------
//                                        ACTIVITY CLASS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------


class Activity :public PostContent {
private:
    int type;
    char* value;
public:
    Activity()
    {
        type = 0;
        value = 0;
    }
    void ReadDataFromFile(ifstream& fin)
    {
        int intTemp;
        char temp[40];

        fin >> intTemp;
        type = intTemp;

        fin.ignore();
        fin.getline(temp, 80);

        value = Helper::GetStringFromBuffer(temp);

    }
    void PrintContent()
    {
        if (type == 1)
        {
            cout << " is Feeling ";
        }
        else if (type == 2)
        {
            cout << " is Thinking about ";
        }
        else if (type == 3)
        {
            cout << " is Making ";
        }
        else if (type == 4)
        {
            cout << " is Celebrating ";
        }

        cout << value;
    }
    ~Activity()
    {
        if (value)
        {
            cout << "D activity called" << endl;
            delete [] value;
            value = 0;
        }
    }
};

//------------------------------------------------------------------------------------------------------------
//                                        POST CLASS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------

void Post::ReadDataFromFile(ifstream& fin)
{
    char temp[80];
    fin >> temp;

    postID = Helper::GetStringFromBuffer(temp);

    sharedDate.SetDate(fin);

    fin.ignore();
    fin.getline(temp, 80);

    text = Helper::GetStringFromBuffer(temp);


}

void Post::SetSharedBy(Object*& ptr)
{
    sharedBy = ptr;
    totalPosts++;
}

void Post::AddtoLikedBy(Object*& ptr)
{
    if (likedBy == nullptr)
    {

        likedBy = new Object * [10] {0};
        likedBy[0] = ptr;
        likesOnPost++;
    }
    else
    {
        likedBy[likesOnPost] = ptr;
        likesOnPost++;
    }
}

void Post::PrintPost()
{
    if (sharedDate.isBeforeCurrentDate())
    {
        cout << endl << "---";
        sharedBy->PrintName();
        if (content)
        {
            content->PrintContent();
        }

        if (sharedDate.GreaterDiff() == true)
        {
            sharedDate.Print();
        }
        else if(sharedDate.DifferenceIndays()==0)
        {
            cout << "(1hr)" << endl;
        }
        else
        {
            int result = sharedDate.DifferenceIndays();
            cout << "(" << result << "d)" << endl;
        }

        PrintText();

        if (comments)
        {
            for (int i = 0; comments[i] != 0; i++)
            {
                comments[i]->PrintComment();
            }
        }
    }
    else
    {
        cout << "No post Found." << endl;
    }
}

void Post::ViewLikedBy()
{
    if (sharedDate.isBeforeCurrentDate())
    {
        cout << "Post Liked By: " << endl;

        for (int i = 0; i < likesOnPost; i++)
        {
            likedBy[i]->PrintInfo();
        }
    }
    else
    {
        cout << "No Post Found." << endl;
    }
}

void Post::PrintasMemory()
{
    if (sharedDate.isBeforeCurrentDate())
    {
        cout << endl << "---";
        sharedBy->PrintName();
        if (content)
        {
            content->PrintContent();
        }

        if (sharedDate.GreaterDiff() == true)
        {
            
            sharedDate.Print();
        }
        else
        {
            cout << "(1hr)" << endl;
        }

        PrintText();
    }
    else
    {
        cout << "No post Found." << endl;
    }
}

void Post::AddComment(Comment*& ptr)
{
    if (comments == 0)
    {
        comments = new Comment * [10] {0};
        comments[0] = ptr;
        totalComments++;
    }
    else
    {
        comments[totalComments] = ptr;
        totalComments++;
    }
}

int Post::YearDifference()
{
    int result = sharedDate.DifferenceIsYears();

    return result;
}

void Post::AddContent(PostContent* ptr)
{
    content = ptr;
}

void Post::PrintSharedBy()
{
    sharedBy->PrintName();
}

void Post::PrintText()
{
    cout <<"\t\"" << text <<"\"" << endl;
  
}

Post::Post(Object*& user, const char* _text)//only called when memory made
{
        totalPosts++;
        sharedBy = user;
        text = Helper::GetStringFromBuffer(_text);
        comments = 0;
        totalComments = 0;
        content = 0;
        likedBy = 0;
        likesOnPost = 0;
        sharedDate.SetDateToCurrentDate();

        string poststr = "post";
        // Concatenate the string "post" with the integer postNumber
        string concatenated = poststr + to_string(totalPosts);
        char* result = new char[concatenated.length() + 1];
        strcpy_s(result, concatenated.length() + 1, concatenated.c_str());

        postID = Helper::GetStringFromBuffer(result);

    
}

Post::~Post()
{
    cout << "D Post called." << endl;
    if (comments)
    {
        for (int i = 0; i < totalComments; i++)
        {
            if(comments[i])
               delete comments[i];
        }
        delete[]comments;
        comments = 0;
    }
    if (content)
    {
        delete[]content;
        content = 0;
    }
}
//------------------------------------------------------------------------------------------------------------
//                                        MEMORY CLASS BLUEPRINT
//-------------------------------------------------------------------------------------------------------------

class Memory :public Post {
private:
    Post* originalPost;
public:
    Memory()
    {
        originalPost = 0;
    }
    Memory(Post*& ptr, const char* NewText, Object*& objPtr): Post(objPtr,NewText)
    {

        originalPost = ptr;

    }
   
    void PrintPost()
    {
            cout<<endl << "~~~";
            PrintSharedBy();
            cout << " shared a memory" << "~~~(1hr)" << endl;
            cout << "--->";
            PrintText();
            Date oldDate = originalPost->GetDate();
            int yearsDiff = oldDate.DifferenceIsYears();
            cout << "\t\t~~~ " << yearsDiff << " years ago ~~~" << endl;
            cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
            originalPost->PrintasMemory();
            cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
            cout << endl;
    }
    bool IsMemory()
    {
        return true;
    }
    ~Memory()
    {
        cout << "D for Memory Called" << endl;
        
    }
};
//------------------------------------------------------------------------------------------------------------
//                                        COMMENT CLASS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------
Comment::Comment(Object*& _commentdBy, const char* _text)
{
    char c = 'c';
    TotalComments++;

    stringstream ss;
    ss << TotalComments;

    string result = string(1, c) + ss.str();

    char* commentIdChar = new char[result.length() + 1];
    strcpy_s(commentIdChar,result.length()+1,result.c_str());

    SetValues(commentIdChar, _commentdBy, _text);


}
void Comment::SetValues(char* id, Object*& objPtr, const char* _text)
{
    commentID = Helper::GetStringFromBuffer(id);
    commentedBy = objPtr;
    text = Helper::GetStringFromBuffer(_text);
}

void Comment::PrintComment()
{
    cout<< "\t\t-->";
    commentedBy->PrintName();
    cout << ":" << text << endl;
}

void Comment::SetTotalComments(int totalComments)
{
    TotalComments = totalComments;
}
Comment::~Comment()
{
    cout << "D Comment called." << endl;
    if (commentedBy!=nullptr)
        commentedBy = 0;
    if (text)
        delete[]text;
    if (commentID)
        delete[]commentID;
}
//------------------------------------------------------------------------------------------------------------
//                                        CONTROLLER CLASS BLUEPRINT
//-------------------------------------------------------------------------------------------------------------
class Controller {
    User** AllUsers;
    Page** AllPages;
    Post** AllPosts;
    int totalUsers;
    int totalPages;
    int totalPosts;

public:
    User* SearchUserByID(const char*);
    Page* SearchPageByID(const char*);
    Object* SearchObjByID(const char*);
    Post* SearchPostByID(const char*);
    void LoadAllActivity(const char*);
    void LoadAllUsers(const char*);
    void LoadAllPages(const char*);
    void LoadAllPosts(const char*);
    void LoadAllComments(const char*);
    void LinkUsersAndPages();
    void LoadData();
    void Run();
    ~Controller();

};

//------------------------------------------------------------------------------------------------------------
//                                        PAGE CLASS BLUEPRINT PLUS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------
class Page: public Object {
    char* Title;

public:
    Page()
    {
        Title = 0;
    }
    void ReadDataFromFile(ifstream&);
    bool IDMatch(const char*);
    void PrintInfo();
    void PrintName();
    void PrintLatestPosts();
    void Run();
    void ViewHome();
    void ViewMemory();
    ~Page();
};


void Page::Run()
{
    PrintName();
    cout << endl;
    ViewObjectsTimeline();

}
void Page::ReadDataFromFile(ifstream& fin)
{
    char temp[40];
    fin >> temp;

    SetID(temp);
   
    fin.ignore();// Ignore the newline character after reading ID

    fin.getline(temp, 40); // Read the entire line for the title
    Title = Helper::GetStringFromBuffer(temp);

}

bool Page::IDMatch(const char* pageID)
{
    if (strcmp(pageID,GetID()) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Page::PrintInfo()
{
    cout << GetID() << " - " << Title << endl;

}

void Page::PrintName()
{
    cout << Title;
}

void Page::ViewHome()
{
    //does nothing for now as output not required

}

void Page::ViewMemory()
{
   //does nothing for now as output of memory for page not required
}

void Page::PrintLatestPosts()
{
    for (int i = 0; i < posts; i++)
    {
        Date dateShared = Timeline[i]->GetDate();
        if (dateShared.CompareDateWithCurrentDate())
            Timeline[i]->PrintPost();

    }
}
Page::~Page()
{
    cout << "D Page Called" << endl;
    if (Title)
    {
        delete[]Title;
        Title = 0;
    }

}

//------------------------------------------------------------------------------------------------------------
//                                       USER CLASS BLUEPRINT AND DEFINITIONS
//-------------------------------------------------------------------------------------------------------------

class User: public Object{
    char* Fname;
    char* Lname;
    User** FriendList; // null or 10 pointers max
    Page** LikedPages; // null or 10 pointers max
    int friends;
    int pagesFollowed;

public:
    User();
    void AddFriend(User*&);
    void ReadDataFromFile(ifstream&);
    void LikePage(Page*&);
    bool IDMatch(const char*&);
    void ViewFriendList(); // As you displayed students of a society
    void ViewLikedPages(); // iterate through pointers, call list view
    char* GetFname();
    char* GetLname();
    void PrintName();
    void PrintInfo();
    void ViewHome();
    void PrintLatestPosts();
    void ViewMemory();
    void Run();
    ~User();
};

void User::Run()
{
    PrintInfo();
    cout << "----------------------------------------------------------------------" << endl;
    cout << "Command:      View Friend List" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    ViewFriendList();

    cout << endl << "----------------------------------------------------------------------" << endl;
    cout << "Command:        View Liked Pages" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    ViewLikedPages();

    cout << endl << "----------------------------------------------------------------------" << endl;
    cout << "Command:        View Timeline" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    ViewObjectsTimeline();

}
User::User()
{
   
    Fname = 0;
    Lname = 0;
    FriendList = 0;
    LikedPages = 0;
    friends = 0;
    pagesFollowed = 0;

}
void User::ReadDataFromFile(ifstream& fin)
{
    char temp[40];
    fin >> temp;

    SetID(temp);

    fin >> temp;
    Fname = Helper::GetStringFromBuffer(temp);

    fin >> temp;
    Lname =Helper::GetStringFromBuffer(temp);


}
char* User::GetFname()
{
    return Fname;

}

char* User::GetLname()
{
    return Lname;
}

bool User::IDMatch(const char*& userID)
{
    if (strcmp(userID, GetID()) == 0)
    {
        return true;
    }
    else
        return false;
}
void User::PrintInfo()
{
    cout<< GetID()<<" - " << Fname << " " << Lname << endl;
}

void User::PrintName()
{
    cout << Fname << " " << Lname;
}

void User::AddFriend(User*& _userInfo)
{
    if (friends == 0)
    {
        FriendList = new User * [10];
    }

    if (_userInfo)
    {
        FriendList[friends] = _userInfo;
        friends++;
    }
}
void User::LikePage(Page*& pageInfo)
{
    if (pagesFollowed == 0)
    {
        LikedPages = new Page * [10];
    }
    if (pageInfo)
    {
        LikedPages[pagesFollowed] = pageInfo;
        pagesFollowed++;

    }

}
void User::ViewHome()
{
    PrintName();
    cout << "- Home Page" << endl << endl;
    PrintLatestPosts();
    for (int i = 0; i < friends; i++)
    {
        FriendList[i]->PrintLatestPosts();
    }
    for (int i = 0; i < pagesFollowed; i++)
    {
        LikedPages[i]->PrintLatestPosts();
    
    }
}

void User::PrintLatestPosts()
{
    for (int i = 0; i < posts; i++)
    {
        Date dateShared = Timeline[i]->GetDate();
        if (dateShared.CompareDateWithCurrentDate())
            Timeline[i]->PrintPost();
    }
}

void User::ViewFriendList()
{
    cout << Fname << " " << Lname << " - Friend List: " << endl;

    if (FriendList)
    {
        for (int i = 0; i < friends; i++)
        {
            cout << FriendList[i]->GetID() << " - " << FriendList[i]->Fname << " " << FriendList[i]->Lname << endl;
        }
    }
    else
    {
        cout << "No Friends Added yet." << endl;
    }
}

void User::ViewLikedPages()
{
    cout << Fname << " " << Lname << " - Liked Pages: " << endl;

    if (LikedPages)
    {
        for (int i = 0; i < pagesFollowed; i++)
        {
            LikedPages[i]->PrintInfo();
        }
    }
    else
    {
        cout << "No liked Pages yet.";
    }
}

void User::ViewMemory()
{
    cout << "We hope you enjoy looking back and sharing your memories on Facebook, from the most recent to those long ago." << endl << endl;
    for (int i = 0; i < posts; i++)
    {
        int resultOfYearDiff = Timeline[i]->YearDifference();
        if (resultOfYearDiff != 0 && resultOfYearDiff>0)
        {
            cout << "On this Day" << endl << resultOfYearDiff << " Years Ago " << endl;
            Timeline[i]->PrintPost();
        }


    }
}
User::~User()
{
    cout << "D User Called" << endl;
    // Delete FriendList array
    if (FriendList)
    {
        delete[] FriendList;
        FriendList = nullptr;
    }

    // Delete LikedPages array
    if (LikedPages)
    {
        delete[] LikedPages;
        LikedPages = nullptr;
    }
    if (Fname)
    {
        delete[]Fname;
        Fname = nullptr;
    }
    if (Lname)
    {
        delete[]Lname;
        Lname = nullptr;
    }
}



//------------------------------------------------------------------------------------------------------------
//                                        CONTROLLER CLASS DEFINITIONS
//-------------------------------------------------------------------------------------------------------------


void Controller::LoadAllUsers(const char* fileName)
{
    totalUsers = 0;
    ifstream fin(fileName);
    // check if file opened successfully
    if (!fin.is_open()) 
{
        cout << "Error: Unable to open file " << fileName << endl;
    }
    else
    {
        fin >> totalUsers;
        AllUsers = new User * [totalUsers];

        for (int i = 0; i < totalUsers; i++)
        {
            AllUsers[i] = new User();
            AllUsers[i]->ReadDataFromFile(fin);
        }
        fin.close();
    }
}

void Controller::LoadAllPages(const char* fileName)
{
    totalPages = 0;
    ifstream fin(fileName);
    if (!fin.is_open())
    {
        cout << "Error: Unable to open file " << fileName << endl;
    }
    else
    {
        fin >> totalPages;
        AllPages = new Page * [totalPages];

        for (int i = 0; i < totalPages; i++)
        {
            AllPages[i] = new Page();
            AllPages[i] -> ReadDataFromFile(fin);
        }

        fin.close();
    }

}

void Controller::LoadAllPosts(const char* fileName)
{
    totalPosts = 0;
    ifstream fin(fileName);

    if (!fin.is_open())
    {
        cout << "Error: Unable to open file " << fileName << endl;
    }
    else
    {
        char temp[40];
        int likedBy = 0;
        fin >> totalPosts;
        AllPosts = new Post * [totalPosts];

        for (int i = 0; i < totalPosts; i++)
        {
            AllPosts[i] = new Post();
            AllPosts[i]->ReadDataFromFile(fin);
            fin >> temp;
            Object* ptr = SearchObjByID(temp);
            AllPosts[i]->SetSharedBy(ptr);
            ptr->AddToTimeline(AllPosts[i]);
            fin >> temp;

            while (strcmp(temp, "-1") != 0)
            {   
                ptr = SearchObjByID(temp);
                AllPosts[i] -> AddtoLikedBy(ptr);
                fin >> temp;
            }

        }
        fin.close();

    }
}

void Controller::LoadAllComments(const char* fileName)
{
    int totalComments = 0;
    ifstream fin(fileName);

    if (!fin.is_open())
    {
        cout << "Error: Unable to open file " << fileName << endl;
    }
    else
    {
        char temp[80];
        fin >> totalComments;

        for (int i = 0; i < totalComments; i++)
        {
            Comment* commentPtr = new Comment();
            fin >> temp;
            char* commentId = Helper::GetStringFromBuffer(temp);
            fin >> temp;
            char* postId = Helper::GetStringFromBuffer(temp);

            Post* postPtr=SearchPostByID(postId);
            postPtr->AddComment(commentPtr);
            fin >> temp;
            Object* objID = SearchObjByID(temp);

            fin.ignore();
            fin.getline(temp,80);//text read
            char* text = Helper::GetStringFromBuffer(temp);

            commentPtr->SetValues(commentId, objID,text);
           
        }
       

    }


}

void Controller::LoadAllActivity(const char* FileName)
{
    ifstream fin(FileName);

    if (!fin.is_open())
    {
        cout << "Error: Unable to open file " << FileName << endl;
    }
    else
    {
        char temp[80];
        while (!fin.eof())
        {
            Activity* activityPtr = new Activity;
            fin >> temp;
            Post* Postptr = SearchPostByID(temp);
            Postptr->AddContent(activityPtr);
            activityPtr->ReadDataFromFile(fin);

        }

    }
}

void Controller::LinkUsersAndPages()
{
    ifstream fin("UserPageAssociation.txt");
    if (!fin.is_open())
    {
        cout << "Error: Unable to open file " << endl;
    }

    else
    {
        while (!fin.eof())
        {
            char userID[10];
            fin >> userID;
            User* temp = nullptr;

            if (strcmp(userID, "-1") != 0)
            {
                temp = SearchUserByID(userID);
                char friendID[10];
                fin >> friendID;
                while (strcmp(friendID, "-1") != 0)
                {
                    User* tempFriend = SearchUserByID(friendID);
                    temp->AddFriend(tempFriend);
                    fin >> friendID;
                }
            
             
                char pageID[10];
                fin >> pageID;

                while (strcmp(pageID, "-1") != 0)
                {
                    Page* tempPage = SearchPageByID(pageID);
                    temp->LikePage(tempPage);
                    fin >> pageID;
                }
            }
        }
        fin.close();
    }
}

User* Controller::SearchUserByID(const char* userID)
{
    for (int i = 0; i < totalUsers; i++)
    {
        if (AllUsers[i]->IDMatch(userID) == true)
        {
            return AllUsers[i];
        }
    }
    return NULL;

}

Page* Controller::SearchPageByID(const char* pageID)
{
    for (int i = 0; i < totalPages; i++)
    {
        if (AllPages[i]->IDMatch(pageID) == true)
        {
            return AllPages[i];
        }
    }

    return NULL;

}

Object* Controller::SearchObjByID(const char* objID)
{
    Object* temp = SearchUserByID(objID);
    if (temp == nullptr)
    {
        temp = SearchPageByID(objID);
    }

    return temp;

}

Post* Controller::SearchPostByID(const char* postid)
{
    for (int i = 0; i < totalPosts; i++)
    {
        if (AllPosts[i]->IDMatch(postid))
        {
            return AllPosts[i];
        }
    }

    return NULL;

}

Controller::~Controller()
{
    for (int i = 0; i < totalUsers; ++i)
    {
        delete AllUsers[i];
    }
    delete[] AllUsers;
    AllUsers= 0;

    for (int i = 0; i < totalPages; i++)
    {
        delete AllPages[i];
    }
    delete[]AllPages;
    AllPages = 0;

    delete[] AllPosts;
    AllPosts = 0;

}

void Controller::Run()
{
    Date systemDate(17, 4, 2024);
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command \t Set System Date as ";
    systemDate.Print();
    cout << "----------------------------------------------------------------" << endl;
    cout << "System Date: \t";
    systemDate.Print();
    Date::SetCurrentDate(systemDate);


    const char* ObjId = "u7";
    Object *CurrentUser= SearchObjByID(ObjId);
    CurrentUser->PrintName();
    cout<<" Set as Current User" << endl;
    CurrentUser->Run();
 
    const char* postname = "post5";
    Post* postPtr = SearchPostByID(postname);
    cout << endl << endl;
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewLikedList of " << postname << endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr->ViewLikedBy();

    cout << endl << endl;
    cout << "----------------------------------------------------------------" << endl;

    cout << "Command:\t LikePost " << postname << endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr->AddtoLikedBy(CurrentUser);

    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewLikedList of " << postname << endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr->ViewLikedBy();

    cout << endl << endl;
    const char* pageId = "p1";
    Page* pagePtr = SearchPageByID(pageId);
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewPage("<< pageId << ")" << endl;
    cout << "----------------------------------------------------------------" << endl;
    pagePtr->Run();


    cout << endl << endl;
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewHome" << endl;
    cout << "----------------------------------------------------------------" << endl;
    CurrentUser->ViewHome();

    cout << endl << endl;
    const char* post_Id = "post8";
    postPtr = SearchPostByID(post_Id);

    const char* newComment = "Thanks for the wishes.";
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t PostComment" << "(" << post_Id << "," << newComment << ")" << endl;
    cout << "----------------------------------------------------------------" << endl;
    Comment* commentPtr = new Comment(CurrentUser,newComment);
    postPtr->AddComment(commentPtr);

    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewPost " << post_Id << endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr->PrintPost();

    cout << endl << endl;
    post_Id = "post4";
    postPtr = SearchPostByID(post_Id);

    newComment = "Waiting to know your success in Result";
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t PostComment" << "(" << post_Id << "," << newComment << ")" << endl;
    cout << "----------------------------------------------------------------" << endl;
    commentPtr = new Comment(CurrentUser, newComment);
    postPtr->AddComment(commentPtr);

    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewPost " << post_Id << endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr->PrintPost();


    cout << endl << endl;
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t SeeYourMemories " << endl;
    cout << "----------------------------------------------------------------" << endl;
    CurrentUser->ViewMemory();

    cout << endl << endl;
    post_Id = "post10";
    const char* newText = "Never thought I will be specialist in this field...";
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ShareMemory (" <<post_Id<< " , "<<newText<<")"<<endl;
    cout << "----------------------------------------------------------------" << endl;
    postPtr = SearchPostByID(post_Id);
    if (CurrentUser->PostBelongsToCurrentUser(postPtr))
    {
        Memory* ptr = new Memory(postPtr, newText, CurrentUser);
        CurrentUser->AddToTimeline(ptr);
    }
    else
    {
        cout << "No post Found to share." << endl;
    }

    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewTimeLine " << endl;
    cout << "----------------------------------------------------------------" << endl;
    CurrentUser->ViewObjectsTimeline();


    cout << endl << endl << endl;

   

    ObjId = "u11";
    CurrentUser = SearchObjByID(ObjId);
    CurrentUser->PrintName();
    cout << " Set as Current User" << endl;

    cout << endl << endl;
    cout << "----------------------------------------------------------------" << endl;
    cout << "Command: \t ViewHome" << endl;
    cout << "----------------------------------------------------------------" << endl;
    CurrentUser->ViewHome();

    cout << "DESTRUCTORS CHECK" << endl;

}
void Controller::LoadData()
{
    LoadAllUsers("Users.txt");
    LoadAllPages("Pages.txt");
    LoadAllPosts("Posts.txt");
    LoadAllComments("Comments.txt");
    LoadAllActivity("Activity.txt");
    LinkUsersAndPages();
}


int main()
{
    Controller mainApp;
    mainApp.LoadData();
    mainApp.Run();

    return 0;
}
