#include "MysqlConn.h"

MysqlConn::MysqlConn()
{
	mysql = mysql_init(nullptr);
	//设置编码
	mysql_set_character_set(mysql, "utf8");
}

MysqlConn::~MysqlConn()
{
	if (mysql != nullptr) {
		mysql_close(mysql);
	}
	freeResult();
}

bool MysqlConn::connect(string user,string password, string db, string ip,int port)
{
	MYSQL* ptr=mysql_real_connect(mysql, ip.c_str(), user.c_str(), password.c_str(), db.c_str(), port,NULL,0);
	if (ptr != nullptr)return true;
	return false;
}

bool MysqlConn::upadate(string sql)
{
	int ret=mysql_query(mysql, sql.c_str());
	if (ret == 0)return true;
	return false;
}

bool MysqlConn::query(string sql)
{
	freeResult();
	//成功得到结果集
	int ret = mysql_query(mysql, sql.c_str());
	if (ret == 0) {
		this->result=mysql_store_result(mysql);
		return true;
	}
	return false;
}

bool MysqlConn::next()
{
	if (result != nullptr) {
		//每次取一行
		 row=mysql_fetch_row(result);
		 if (row != nullptr)return true;
	}
	return false;
}

string MysqlConn::value(int index)
{
	int rowCnt = mysql_num_fields(result);
	//越界
	if (index >= rowCnt || index < 0)return string();
	//二进制，会有\0情况
	char* val = row[index];
	//返回所有字段的长度，数组，其实数组长度就是rowCnt
	unsigned long length=mysql_fetch_lengths(result)[index];
	//不会以/0结束
	return string(val,length);
}

void MysqlConn::freeResult()
{
	if (result != nullptr) {
		mysql_free_result(result);
		result = nullptr;
	}
}

bool MysqlConn::transaction()
{

	return mysql_autocommit(mysql,false);
}

bool MysqlConn::commit()
{

	return mysql_commit(mysql);
}

bool MysqlConn::rollback()
{
	return mysql_rollback(mysql);
}

void MysqlConn::refreshAliveTime()
{
	m_alivetime = steady_clock::now();
}

long long MysqlConn::getAliveTime()
{
	//纳秒
	nanoseconds res = steady_clock::now() - m_alivetime;
	//转为毫秒,模板类，高精度--->低精度
	milliseconds millsec = duration_cast<milliseconds>(res);
	//多少个毫秒
	return millsec.count();
}
