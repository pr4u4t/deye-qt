#include <QtTest>

#include <inverterrepository.h>
#include <udpdiscoveryserver.h>
#include <udpdiscoveryclient.h>

class BaseTest : public QObject{
    Q_OBJECT

public:

    static constexpr const char* REPO_DIR = "../deye-data-collector/inverters";
    static constexpr const char* URL = "/dev/ttyUSB0";

	BaseTest(const QString& url = URL, QObject* parent = nullptr) 
        : QObject(parent) 
        , m_url(url){
		qDebug() << "BaseTest constructor";
	}

	~BaseTest() override {
		qDebug() << "BaseTest destructor";
	}

	void setUrl(const QString& url) {
		m_url = url;
		qDebug() << "Custom argument set:" << m_url;
	}

private slots:

    void initTestCase_data(){
        qDebug("Creates a global test data table.");
    }

    void initTestCase(){
        qDebug("Called before the first test function is executed.");
        //QLoggingCategory::setFilterRules("*.debug=false");
    }

    void init(){
        qDebug("Called before each test function is executed.");
    }

    void checkInverterRepository(){
		qDebug("Check InverterRepository");
		auto repo = InverterRepository::instance(REPO_DIR);
		QVERIFY(repo->path().isEmpty() == false);
		qDebug() << "InverterRepository path:" << repo->path();
        QVERIFY(repo->inverterList().isEmpty() == false); // check that a condition is satisfied
		qDebug() << "InverterRepository inverter list:" << repo->inverterList();
    }

    void checkDummyInverter() {
		qDebug("Check Dummy Inverter");
		auto repo = InverterRepository::instance(REPO_DIR);
		Inverter* inv = repo->create("dummy", "random", "dummy_instance");
		QVERIFY(inv != nullptr);
        QVERIFY(inv->connectDevice() == true);
        const auto report = inv->execReport();
		QVERIFY(report.isEmpty() == false);
		qDebug() << "Dummy Inverter report:" << report;
    }

    void checkModbusInverter() {
        qDebug("Check Modbus Inverter");
        auto repo = InverterRepository::instance(REPO_DIR);
        InverterSettings settings;
        Inverter* inv = repo->create("deye", "3p", "deye_instance");
        QVERIFY(inv != nullptr);
		const auto report = inv->execReport();
    }

    void checkManufacturers() {
		qDebug() << "Check InverterRepository manufacturers";
		auto repo = InverterRepository::instance(REPO_DIR);
		const auto manufacturers = repo->manufacturers();
		qDebug() << "Manufacturers:" << manufacturers;
		QVERIFY(manufacturers.isEmpty() == false);
    }

    void checkModels() {
		qDebug() << "Check InverterRepository models";
		auto repo = InverterRepository::instance(REPO_DIR);
		const auto manufacturers = repo->manufacturers();

        for (const auto& manufacturer : manufacturers) {
            const auto models = repo->models(manufacturer);
            qDebug() << "Models for manufacturer" << manufacturer << ":" << models;
            QVERIFY(models.isEmpty() == false);
        }
    }

	void checkUdpDiscovery() {
		qDebug("Check UDP Discovery");
		auto discovery = new UdpDiscoveryServer(this, 9001, 45454, "Voltron", "1.0.0", 5000);
		QVERIFY(discovery != nullptr);
		QVERIFY(discovery->start() == true);

		auto client = new UdpDiscoveryClient(this, 45454, "Voltron");
		QVERIFY(client != nullptr);
		QVERIFY(client->start() == true);

        QEventLoop loop;
        QTimer timeout;
        timeout.setSingleShot(true);
        timeout.setInterval(10000); // 10 second timeout

        // Connect signals
        //connect(client, &UdpDiscoveryClient::serviceDiscovered, &loop, &QEventLoop::quit);
        connect(&timeout, &QTimer::timeout, &loop, &QEventLoop::quit);

        timeout.start();
        loop.exec(); // Wait until one of the signals is emitted

        // Verify results
        QVERIFY(!timeout.isActive());
	}

    void cleanup(){
        qDebug("Called after every test function.");
    }

    void cleanupTestCase(){
        qDebug("Called after the last test function was executed.");
    }

private:

    QString m_url;
};

int main(int argc, char* argv[]){
    QCoreApplication app(argc, argv);

    // Set up command line parser
    QCommandLineParser parser;
    parser.setApplicationDescription("My Qt Test with custom arguments");
    parser.addHelpOption();

    parser.addOption({ { "u", "url" }, "Specify url to modbus inverter", "url" });

    // Process the command line arguments
    parser.process(app);

    // Create test instance
    BaseTest test;

    // Set the custom argument if provided
    if (parser.isSet("url")) {
        test.setUrl(parser.value("url"));
    }

    // Run the test and return the result
    return QTest::qExec(&test, app.arguments());
}

#include "BaseTest.moc"
