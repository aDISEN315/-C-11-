#include "ConnectionPool.h"

ConnectionPool& ConnectionPool::getinstance()
{
    //作用域不变，但是生命周期长，整个进程
    static ConnectionPool instance;
    return instance;
    // TODO: 在此处插入 return 语句
}

shared_ptr<MysqlConn> ConnectionPool::getConnection()
{
    unique_lock<mutex> locker(m_mutex);
    while (m_connQueue.empty()) {
        //说明队列为空timeout
        if (cv_status::timeout == m_cond.wait_for(locker, chrono::milliseconds(timeout))) {
            //判断是否超时
            if (m_connQueue.empty()) {
                continue;
            }
        }
    }
    //第二个参数是，，删除器
    shared_ptr<MysqlConn> conptr(m_connQueue.front(), [this](MysqlConn* conn) {
        lock_guard<mutex> locker(m_mutex);
        conn->refreshAliveTime();
        //共享资源
        m_connQueue.push(conn);
        });
    m_connQueue.pop();
    //本意是唤醒生产者，但是消费者也会唤醒，但是在上方while循环里，不会出来
    m_cond.notify_all();

    //不用--将数据库连接池回收-------不是内存回收
    return conptr;
}

ConnectionPool::~ConnectionPool()
{
    //判断任务队列是否为空
    while (!m_connQueue.empty()) {
        MysqlConn* conn = m_connQueue.front();
        m_connQueue.pop();
        delete conn;
    }
}

ConnectionPool::ConnectionPool()
{
    //加载配置文件
    if (!praseJsonFile()) {
        return;
    }
    //初始化数据库连接
    for (int i = 0; i < minSize; i++) {
        addConnection();
    }
    //创建两个线程去监听，生成/销毁数据库连接
    //template< class Function, class... Args >
    //explicit thread(Function && f, Args&&... args);

    //因为单例模式，所以this，不能阻塞主线程，需要线程分离
    thread producer(&ConnectionPool::produceConnection,this);
    thread recycler(&ConnectionPool::recycleConnection,this);

    producer.detach();
    recycler.detach();
}

bool ConnectionPool::praseJsonFile()
{
    ifstream ifs("dbconf.json");
    Reader rd;
    Value root;
    rd.parse(ifs, root);
    /**
{
    "ip": "127.0.0.1",
    "port": 3306,
    "userName": "root",
    "userPassWord":"Yuan3056818080",
    "dbName":"testdb",
    "minSize":100,
    "maxSize":1024,
    "maxIdTime":5000,
    "timeout":1000   每次等待最多1000ms
}
*/
    if (root.isObject()) {
        m_ip = root["ip"].asString();
        m_port = root["port"].asInt();
        m_user = root["userName"].asString();
        m_pass = root["userPassWord"].asString();
        m_db = root["dbName"].asString();
        minSize = root["minSize"].asInt();
        maxSize = root["maxSize"].asInt();
        maxIdTime = root["maxIdTime"].asInt();
        timeout = root["timeout"].asInt();
        return true; 
    }
}

void ConnectionPool::produceConnection()
{
    //调用完后阻塞，阻塞不消耗cpu
    while (1) {
        unique_lock<mutex> locker(m_mutex);
        //用while()唤醒时，会重新判断条件，当前是一个生产者，所以没事。
        //如果多个线程，会出问题
        while (m_connQueue.size() >= minSize) {
            m_cond.wait(locker);
        }
        addConnection();
        m_cond.notify_all();
    }
}

void ConnectionPool::recycleConnection()
{
    while (1) {
        //定时监测
        this_thread::sleep_for(chrono::milliseconds(500));
        lock_guard<mutex> locker(m_mutex);
        while (m_connQueue.size() > minSize) {
            MysqlConn* con = m_connQueue.front();
            if (con->getAliveTime() >= maxIdTime) {
                m_connQueue.pop();
                delete con;
            }
            else {
                break;
            }
        }
    }
}

void ConnectionPool::addConnection()
{
    MysqlConn* conn = new MysqlConn();
    conn->connect(m_user, m_pass, m_db, m_ip, m_port);
    conn->refreshAliveTime();
    m_connQueue.push(conn);
}
