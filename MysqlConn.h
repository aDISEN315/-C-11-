#pragma once
#include<string>
#include<chrono>
#include<mysql.h>
using namespace std;

using namespace chrono;
class MysqlConn
{
public:
	//初始化数据库
	MysqlConn();
	//释放
	~MysqlConn();
	//连接
	bool connect(string user, string password, string db,string ip,int port = 3306);
	//更新数据库insert,update,delete
	bool upadate(string sql);
	//查询数据库
	bool query(string sql);
	//遍历查询得到的结果集i
	//next取出一条记录
	bool next();
	//value取字段
	string value(int index);


	//事务操作
	bool transaction();
	//提交事务
	bool commit();
	//事务回滚
	bool rollback();
	//刷新起始空闲时间点
	void refreshAliveTime();

	//计算连接存活的总时长
	long long getAliveTime();

private:
	//释放结果集
	void freeResult();


	MYSQL* mysql=nullptr;
	MYSQL_RES* result = nullptr;
	//源码定义row为char **  字符串数组
	MYSQL_ROW row = nullptr;

	//绝对时间
	steady_clock::time_point m_alivetime;
};

