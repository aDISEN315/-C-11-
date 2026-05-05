#pragma once
#include<queue>
#include<mutex>
#include<condition_variable>
#include<json/json.h>
#include"MysqlConn.h"
//读文件
#include<fstream>
using namespace Json;
using namespace std;


class ConnectionPool

{
public:
	//单例模式
	//静态局部变量，懒汉模式  1>双重互斥锁2>static A a
	//饿汉模式，未使用就创建、
	static ConnectionPool& getinstance();
	ConnectionPool(const ConnectionPool& obj) = delete;
	ConnectionPool& operator=(const ConnectionPool& obj) = delete;
	shared_ptr<MysqlConn> getConnection();
	~ConnectionPool();
private:
	ConnectionPool();
	bool praseJsonFile();

	//生产/销毁线程
	void produceConnection();
	void recycleConnection();
	void addConnection();
	string m_ip;
	string m_user;
	string m_pass;
	string m_db;
	unsigned int m_port;
	int minSize;
	int maxSize;
	//超时时常
	int timeout;
	//最大空闲时间
	int maxIdTime;
	
	
	//互斥锁，保护队列、
	
	mutex m_mutex;
	queue<MysqlConn*>m_connQueue;

	condition_variable m_cond;
};

