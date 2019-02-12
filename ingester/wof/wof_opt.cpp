#include "wof_opt.h"
#include "../fuse2.9.7/fuse_opt.h"

int wof_opt_proc(void* data, const char* arg, int key, struct fuse_args* outargs)
{
	switch (key)
	{
	case KEY_HELP:
		fprintf(stderr, "ingester: to quickly ingest files to WOS.\n"
			"Copyright (C) 2016    Ying LI (Mr.Ying.lee@Gmail.com)\n"
			"usage: %s Folder_to_Ingest [options]\n"
			"All the following options are MANDATORY:\n"
			"    -w  <Wos IP>        The WOS cluster IP address\n"
			"    -p  <wos Policy> 	 The WOS policy for file uploading\n"
			//"All the following options are MANDATORY if cassandra is used:\n"
			//"    -c  <Cassandra IP>  The Cassandra cluster IP address\n"
			//"    -n <Name Space>     The name space of Cassandra (""wof"" by default)\n"
			"All the following options are OPTIONAL, but critical to performance:\n"
			"    -u <Upload Threads> The number of upload threads (0: NO multi threaded, max:500, default:10)\n"
			"    -s <Unit Size> The unit size for uploading (in Ms) (min:1,default:32)\n"
			"general options:\n"
			"    -h   --help      print help\n"
			"    -V   --version   print version\n"
			"Example: %s ~/ofs -w 192.168.1.2 -p all -u 10 -s 32\n"
			, outargs->argv[0], outargs->argv[0]);

		//fuse_opt_add_arg(outargs, "-ho");
		//fuse_main(outargs->argc, outargs->argv, &wof_oper, nullptr);
		exit(1);

	case KEY_VERSION:
		fprintf(stderr, "ingester version 1.0.0\n");
		//fuse_opt_add_arg(outargs, "--version");
		//fuse_main(outargs->argc, outargs->argv, &wof_oper, nullptr);
		exit(0);
	}
	return 1;
}

#define WOS_DEFAULT_IP 			"192.168.2.11"
#define WOS_DEFAULT_POLICY 		"all"
#define WOSFS_PATH_FIX_01 		0

//char wof_default_meta_path[] = OFS_DEFAULT_META_PATH;
//char wof_default_file_path[] = OFS_DEFAULT_FILE_PATH;

char wos_default_ip[] = WOS_DEFAULT_IP;
char wos_default_policy[] = WOS_DEFAULT_POLICY;

struct fuse_args args;

struct wof_global_config wof_global_conf;

void init_global_config(char* mnt_path)
{
	memset(&wof_global_conf, 0, sizeof(wof_global_conf));

	/*for (int i=0;i<argc;i++)
	{
	printf("No:%d =%s", i,argv[i]);
	//OFS_DEBUGLOG(OFS_LOG_FILEOP, "No:%d =%s",i, argv[i]);
	}*/

	wof_global_conf.folder_to_upload = mnt_path;

	//wof_global_conf.file_log_path = wof_default_meta_path;
	//wof_global_conf.file_cache_path = wof_default_file_path;
	wof_global_conf.cassandra_ip = "127.0.0.1";
	wof_global_conf.wos_ip = wos_default_ip;
	wof_global_conf.wos_policy = wos_default_policy;
	//wof_global_conf.instancename = "test1";

	//wof_global_conf.wof_debug = OFS_LOG_ERRORS || OFS_LOG_FILEOP || OFS_LOG_WARN;
	//wof_global_conf.wof_buffer = 0;
	//wof_global_conf.file_cache_for_create = 0;
	wof_global_conf.name_space = "wof";
	wof_global_conf.uploadthreads = 100;
	wof_global_conf.unit_size = 32;
}


std::string  check_global_config()
{
	//if (wof_global_conf.uploadthreads < 10)
	//	wof_global_conf.uploadthreads = 10;
	//else
	if (wof_global_conf.uploadthreads > 480)
		wof_global_conf.uploadthreads = 480;

	
	std::string error = "";

	//if (0 != wof_global_conf.wof_buffer)
	//	if (wof_global_conf.wof_buffer < OFS_1MiB) //LY: The buffer should be big enough, maybe 64M
	//		wof_global_conf.wof_buffer = OFS_1MiB;

	//OFS_DEBUGLOG(OFS_LOG_FILEOP, ":OFS:: file_cache_path=%s,file_log_path=%s, wos_ip=%s, wos_policy=%s, cassandra_ip=%s, wosfs_debug=%d, wosfs_buffer=%d", wof_global_conf.file_cache_path, wof_global_conf.file_log_path, wof_global_conf.wos_ip, wof_global_conf.wos_policy, wof_global_conf.cassandra_ip, wof_global_conf.wof_debug, wof_global_conf.wof_buffer);

	struct stat stbuf;

	//if (stat(wof_global_conf.file_log_path, &stbuf) != 0)
	//{
	//	//error = error + "\n Please check your file log path parameter: -fl: \n " + wof_global_conf.file_log_path + " doesn't exist or cannot be accessed.";
	//	wof_global_conf.file_log_path = nullptr;//Disable LOG
	//}

	//if (stat(wof_global_conf.file_cache_path, &stbuf) != 0)
	//{
	//	error = error + "\n Please check your file log path parameter: -fc: \n " + wof_global_conf.file_cache_path + " doesn't exist or cannot be accessed.";
	//}

	//if (wof_global_conf.file_log_path != nullptr)
	//	if (strcmp(wof_global_conf.file_cache_path, wof_global_conf.file_log_path) == 0)
	//	{
	//		error = error + "\n Please check your file log path (-fl) shouldn't be the same as your file cache path (-fc)";
	//	}

	// To init lock system
	/*lock_conf.cassandra_ip = strdup(wof_global_conf.cassandra_ip);
	lock_conf.instancename = strdup(wof_global_conf.instancename);
	lock_conf.name_space = strdup(wof_global_conf.name_space);
	lock_conf.ttl_read = wof_global_conf.ttl_read;
	lock_conf.ttl_write = wof_global_conf.ttl_write;
*/
	return error;
}
