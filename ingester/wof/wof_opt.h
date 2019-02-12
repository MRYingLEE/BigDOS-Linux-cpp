#pragma once

#ifndef OFS_OPT_H_
#define OFS_OPT_H_

#ifndef FUSE_USE_VERSION
#define FUSE_USE_VERSION 29
#endif

#include <time.h>
#include <sys/types.h>

//
#include <errno.h>

#include <execinfo.h>
//
#include <stdlib.h>
#include <unistd.h>
#include <syslog.h>

#ifndef FUSE_USE_VERSION
#define FUSE_USE_VERSION 29
#endif
#include <fuse.h>
//
#include <string.h>
#include <unistd.h>


#include <dirent.h>
#include <errno.h>
#include <sys/time.h>
#ifdef HAVE_SETXATTR  //LY: File Extended Attributes. Maybe I will support later.
#include <sys/xattr.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <stddef.h>
#include <pthread.h>
#include <vector>
#include <wos_cluster.hpp>
#include <wos_obj.hpp>

#include <syslog.h>
#include<pthread.h>
#include <limits.h>
#include <exception>
#include <map>
#include <utility>
#include <string>
#include <iostream>
#include <fstream>      // std::fstream
#include <string>
#include <boost/filesystem.hpp>

#include <boost/format.hpp>
////#include <boost/convert.hpp>
#include <unistd.h>
#include <string>       // std::string
#include <iostream>     // std::cout
#include <sstream>      // std::stringstream
/* strrchr example */
//
#include <string.h>
#include <boost/system/config.hpp>
#include <boost/cstdint.hpp>
#include <boost/assert.hpp>
#include <boost/noncopyable.hpp>
#include <boost/utility/enable_if.hpp>
#include <ostream>
#include <string>
#include <stdexcept>
#include <functional>
#include <climits>

// TODO: undef these macros if not already defined
#include <boost/cerrno.hpp>
#include <limits>
#include <string>
//#include <cassandra.h>
#include <city_hasher.hh>
#include <cuckoohash_map.hh>

#include "../fuse2.9.7/fuse_opt.h"

//#define OFS_DEFAULT_META_PATH 		"/ofs.lnk/"
//#define OFS_DEFAULT_FILE_PATH 		"/ofs.file/"



#define OFS_OPT(t, p, v) { t, offsetof(struct wof_global_config, p), v }
///**
//* Last option.	 An array of 'struct fuse_opt' must end with a NULL
//* template value
//*/
//#define FUSE_OPT_END { NULL, 0, 0 }


enum
{
	KEY_HELP,
	KEY_VERSION,
};

/**
* Key option.	In case of a match, the processing function will be
* called with the specified key.
*/
#define FUSE_OPT_KEY(templ, key) { templ, -1U, key }

//LY: for configuration
struct wof_global_config
{
	char* folder_to_upload;
	//char* wof_magic;
	//char *wosfs_path; 
	//char* file_cache_path; //TODO: check settings //LY: cache folder for files
	//					   //char* file_log_path; //TODO: check settings //LY: cache folder for meta files
	//					   //char* wof_bak_path; //TODO: needed? //LY
	char* cassandra_ip;
	char* wos_ip;
	char* wos_policy;
	/*int wof_debug;
	int wof_buffer;
	long ttl_read;
	long ttl_write;
	int del_method;
	char* instancename;
	int file_cache_for_create;*/
	char* name_space;
	unsigned int uploadthreads;
	unsigned int unit_size;
};

extern struct wof_global_config wof_global_conf;
extern struct fuse_args args;

static struct fuse_opt wof_opts[] = {
	/*OFS_OPT("-i %s", instancename, 0)
	,
	OFS_OPT("-fc %s", file_cache_path, 0)
	,
	OFS_OPT("-cc %i", file_cache_for_create, 0)*/
	//,
	//OFS_OPT("-fl %s", file_log_path, 0)
	//,
	OFS_OPT("-c %s", cassandra_ip, 0)
	,
	OFS_OPT("-w %s", wos_ip, 0)
	,
	OFS_OPT("-p %s", wos_policy, 0)
	,
	/*OFS_OPT("--wos_debug=%i", wof_debug, 0)
	,
	OFS_OPT("--wos_buffer=%i", wof_buffer, 0)
	,

	OFS_OPT("-tr %ld", ttl_read, 0)
	,
	OFS_OPT("-tw %ld", ttl_write, 0)
	,
	OFS_OPT("-del %i", del_method, 0)
	,*/
	OFS_OPT("-n %s", name_space, 0)
	,
	OFS_OPT("-u %ld", uploadthreads, 0)
	,
	OFS_OPT("-s %ld", unit_size, 0)
	,
	FUSE_OPT_KEY("-V", KEY_VERSION),
	FUSE_OPT_KEY("--version", KEY_VERSION),
	FUSE_OPT_KEY("-h", KEY_HELP),
	FUSE_OPT_KEY("--help", KEY_HELP),
	FUSE_OPT_END
};

int wof_opt_proc(void* data, const char* arg, int key, struct fuse_args* outargs);

void init_global_config(char* mnt_path);

std::string  check_global_config();

#endif