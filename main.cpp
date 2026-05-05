// ConnectionPool.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include<memory>
#include"ConnectionPool.h"
#include"MysqlConn.h"

using namespace std;
//单线程--使用和不使用
void op1(int begin, int end) {
    for (int i = begin; i < end; i++) {
        MysqlConn conn;
        conn.connect("root", "Yuan3056818080", "testdb", "127.0.0.1");
        
        char sql[1024];
        sprintf(sql, "INSERT INTO person(id, age, sex, name) VALUES(%d, 2, 'man', 'Tom')", i);
        conn.upadate(sql);
    }
}
void op2(ConnectionPool& pool, int begin, int end) {
    for (int i = begin; i < end; ++i) {
        shared_ptr<MysqlConn> conn = pool.getConnection();
        char sql[1024];
        sprintf(sql, "INSERT INTO person(id, age, sex, name) VALUES(%d, 2, 'man', 'Tom')", i);
        conn->upadate(sql);
    }
}

void test1() {
#if 0
    steady_clock::time_point begin = steady_clock::now();
    op1(0, 5000);
    steady_clock::time_point end = steady_clock::now();
    auto length = end - begin;
    cout << "非连接池，用时：" << length.count() << " 纳秒\t"
        << length.count() / 1e6 << " 毫秒" << endl;
#else
    ConnectionPool& pool =ConnectionPool::getinstance();
    steady_clock::time_point begin = steady_clock::now();
    op2(pool,0, 5000);
    steady_clock::time_point end = steady_clock::now();
    auto length = end - begin;
    cout << "数据库连接池，用时：" << length.count() << " 纳秒\t"
        << length.count() / 1e6 << " 毫秒" << endl;
#endif

}

//多线程--使用和不使用
void test2()
{
#if 0
    MysqlConn conn;
    conn.connect("root", "Yuan3056818080", "testdb", "127.0.0.1");
    steady_clock::time_point begin = steady_clock::now();
    thread t1(op1, 0, 1000);
    thread t2(op1, 1000, 2000);
    thread t3(op1, 2000, 3000);
    thread t4(op1, 3000, 4000);
    thread t5(op1, 4000, 5000);
    //阻塞主线程
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    steady_clock::time_point end = steady_clock::now();
    auto length = end - begin;
    cout << "非连接池，多线程 ，用时：" << length.count() << " 纳秒\t"
        << length.count() / 1e6 << " 毫秒" << endl;
#else
    ConnectionPool& pool = ConnectionPool::getinstance();
    steady_clock::time_point begin = steady_clock::now();
    thread t1(op2,ref(pool), 0, 1000);
    thread t2(op2,ref(pool), 1000, 2000);
    thread t3(op2,ref(pool), 2000, 3000);
    thread t4(op2,ref(pool), 3000, 4000);
    thread t5(op2,ref(pool), 4000, 5000);
    //阻塞主线程2
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    steady_clock::time_point end = steady_clock::now();
    auto length = end - begin;
    cout << "数据库连接池，多线程，用时：" << length.count() << " 纳秒\t"
        << length.count() / 1e6 << " 毫秒" << endl;
#endif
}
//测试是否能连接数据库
int query()
{
    MysqlConn conn;
    if (!conn.connect("root", "Yuan3056818080", "testdb", "127.0.0.1")) {
        cout << "连接数据库失败！" << endl;
        return -1;
    }
    string sql = "INSERT INTO person(id, age, sex, name) VALUES(5, 2, 'man', 'Tom')";
    cout << "连接成功，插入结果: " << conn.upadate(sql) << endl;

    sql = "select * from person";
    conn.query(sql);
    while (conn.next()) {
        cout << conn.value(0) << " ," << conn.value(1) << " ,"
            << conn.value(2) << " ," << conn.value(3)<<endl;
    }
    return 0;
}

int main() {
    //query();
    
    test1();
    //单线程
    //数据库连接池，用时：36341979500 纳秒    36342 毫秒
    //非连接池，用时：106389267700 纳秒       106389 毫秒
    //test2();
    //非连接池，多线程 ，用时：26535273100 纳秒       26535.3 毫秒
    //数据库连接池，多线程，用时：12117331600 纳秒    12117.3 毫秒
    return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
