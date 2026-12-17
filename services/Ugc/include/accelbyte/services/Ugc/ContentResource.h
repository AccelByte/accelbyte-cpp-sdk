// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_UGC_CONTENT_RESOURCE_H_
#define ACCELBYTE_UGC_CONTENT_RESOURCE_H_

#include "models/UgcModels.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>
#include <accelbyte/SDK/Types/HttpResult.h>
#include <accelbyte/SDK/Types/Expected.h>
#include <accelbyte/SDK/HttpUtil/HttpErrorUtil.h>
#include <nlohmann/json.hpp>
#include <future>
#include <optional>
#include <string>

namespace accelbyte::ugc {

// ContentListChannelV1Request — Searches contents within a channel
// GET /ugc/v1/public/namespaces/{namespace}/channels/{channelId}/contents
struct ContentListChannelV1Request {
    // Required fields
    std::string channel_id;

    explicit ContentListChannelV1Request(std::string const& channel_id)
        : channel_id(channel_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> creator;
    std::optional<std::string> ishidden;
    std::optional<std::string> isofficial;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
    std::optional<std::string> subtype;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// ContentListV1Request — Searches contents in a namespace
// GET /ugc/v1/public/namespaces/{namespace}/contents
struct ContentListV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> creator;
    std::optional<std::string> ishidden;
    std::optional<std::string> isofficial;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
    std::optional<std::string> subtype;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// ContentBulkGetV1Request — Retrieves content entries by ID
// POST /ugc/v1/public/namespaces/{namespace}/contents/bulk
struct ContentBulkGetV1Request {
    // Required fields
    models::ModelsPublicGetContentBulkRequest body;

    explicit ContentBulkGetV1Request(models::ModelsPublicGetContentBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentBulkGetByShareCodeV1Request — Retrieves content entries by share code
// POST /ugc/v1/public/namespaces/{namespace}/contents/sharecodes/bulk
struct ContentBulkGetByShareCodeV1Request {
    // Required fields
    models::ModelsGetContentBulkByShareCodesRequest body;

    explicit ContentBulkGetByShareCodeV1Request(models::ModelsGetContentBulkByShareCodesRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetByShareCodeV1Request — Retrieves a content entry by its sharecode
// GET /ugc/v1/public/namespaces/{namespace}/contents/sharecodes/{shareCode}
struct ContentGetByShareCodeV1Request {
    // Required fields
    std::string share_code;

    explicit ContentGetByShareCodeV1Request(std::string const& share_code)
        : share_code(share_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetV1Request — Retrieves a content entry by ID
// GET /ugc/v1/public/namespaces/{namespace}/contents/{contentId}
struct ContentGetV1Request {
    // Required fields
    std::string content_id;

    explicit ContentGetV1Request(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetPreviewRequest — Retrieves the preview for a content entry
// GET /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/preview
struct ContentGetPreviewRequest {
    // Required fields
    std::string content_id;

    explicit ContentGetPreviewRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentCreateS3Request — Uploads UGC content to S3 for a user's channel
// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3
struct ContentCreateS3Request {
    // Required fields
    std::string channel_id;
    std::string user_id;
    models::ModelsPublicCreateContentRequestS3 body;

    explicit ContentCreateS3Request(std::string const& channel_id, std::string const& user_id, models::ModelsPublicCreateContentRequestS3 const& body)
        : channel_id(channel_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateByShareCodeV1Request — Updates UGC content in S3 by sharecode
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
struct ContentUpdateByShareCodeV1Request {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;
    models::ModelsUpdateContentRequestV1 body;

    explicit ContentUpdateByShareCodeV1Request(std::string const& channel_id, std::string const& share_code, std::string const& user_id, models::ModelsUpdateContentRequestV1 const& body)
        : channel_id(channel_id), share_code(share_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileRequest — Updates UGC content in S3 for a user's channel
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}
struct ContentUpdateFileRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateContentRequestV1 body;

    explicit ContentUpdateFileRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateContentRequestV1 const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteByShareCodeV1Request — Deletes a content entry by sharecode
// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
struct ContentDeleteByShareCodeV1Request {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;

    explicit ContentDeleteByShareCodeV1Request(std::string const& channel_id, std::string const& share_code, std::string const& user_id)
        : channel_id(channel_id), share_code(share_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteV1Request — Deletes a content entry for a user
// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentDeleteV1Request {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;

    explicit ContentDeleteV1Request(std::string const& channel_id, std::string const& content_id, std::string const& user_id)
        : channel_id(channel_id), content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateShareCodeV1Request — Updates the sharecode for a content entry
// PATCH /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode
struct ContentUpdateShareCodeV1Request {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateContentShareCodeRequest body;

    explicit ContentUpdateShareCodeV1Request(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateContentShareCodeRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetUserV1Request — Lists content created by a user
// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents
struct ContentGetUserV1Request {
    // Required fields
    std::string user_id;

    explicit ContentGetUserV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ContentUpdateScreenshotsV1Request — Updates screenshots for a content entry
// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
struct ContentUpdateScreenshotsV1Request {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateScreenshotRequest body;

    explicit ContentUpdateScreenshotsV1Request(std::string const& content_id, std::string const& user_id, models::ModelsUpdateScreenshotRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateUploadUrlV1Request — Uploads screenshots for a content entry
// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
struct ContentGenerateUploadUrlV1Request {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsCreateScreenshotRequest body;

    explicit ContentGenerateUploadUrlV1Request(std::string const& content_id, std::string const& user_id, models::ModelsCreateScreenshotRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteScreenshotV1Request — Deletes a screenshot from a content entry
// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}
struct ContentDeleteScreenshotV1Request {
    // Required fields
    std::string content_id;
    std::string screenshot_id;
    std::string user_id;

    explicit ContentDeleteScreenshotV1Request(std::string const& content_id, std::string const& screenshot_id, std::string const& user_id)
        : content_id(content_id), screenshot_id(screenshot_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListChannelRequest — Lists content in a channel
// GET /ugc/v2/public/namespaces/{namespace}/channels/{channelId}/contents
struct ContentListChannelRequest {
    // Required fields
    std::string channel_id;

    explicit ContentListChannelRequest(std::string const& channel_id)
        : channel_id(channel_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ContentListRequest — Lists public content in the namespace
// GET /ugc/v2/public/namespaces/{namespace}/contents
struct ContentListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_official;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> sub_type;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
};

// ContentBulkGetRequest — Retrieves content entries by ID
// POST /ugc/v2/public/namespaces/{namespace}/contents/bulk
struct ContentBulkGetRequest {
    // Required fields
    models::ModelsPublicGetContentBulkRequest body;

    explicit ContentBulkGetRequest(models::ModelsPublicGetContentBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentBulkGetByShareCodeRequest — Retrieves content entries by share code
// POST /ugc/v2/public/namespaces/{namespace}/contents/sharecodes/bulk
struct ContentBulkGetByShareCodeRequest {
    // Required fields
    models::ModelsGetContentBulkByShareCodesRequest body;

    explicit ContentBulkGetByShareCodeRequest(models::ModelsGetContentBulkByShareCodesRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetByShareCodeRequest — Retrieves content by sharecode
// GET /ugc/v2/public/namespaces/{namespace}/contents/sharecodes/{shareCode}
struct ContentGetByShareCodeRequest {
    // Required fields
    std::string share_code;

    explicit ContentGetByShareCodeRequest(std::string const& share_code)
        : share_code(share_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetRequest — Retrieves a content entry by ID
// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}
struct ContentGetRequest {
    // Required fields
    std::string content_id;

    explicit ContentGetRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentCreateRequest — Creates content in a user's channel
// POST /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents
struct ContentCreateRequest {
    // Required fields
    std::string channel_id;
    std::string user_id;
    models::ModelsContentRequest body;

    explicit ContentCreateRequest(std::string const& channel_id, std::string const& user_id, models::ModelsContentRequest const& body)
        : channel_id(channel_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateByShareCodeRequest — Updates UGC content in S3 by sharecode
// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
struct ContentUpdateByShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;
    models::ModelsUpdateContentRequest body;

    explicit ContentUpdateByShareCodeRequest(std::string const& channel_id, std::string const& share_code, std::string const& user_id, models::ModelsUpdateContentRequest const& body)
        : channel_id(channel_id), share_code(share_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteByShareCodeRequest — Deletes content by sharecode
// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
struct ContentDeleteByShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;

    explicit ContentDeleteByShareCodeRequest(std::string const& channel_id, std::string const& share_code, std::string const& user_id)
        : channel_id(channel_id), share_code(share_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteRequest — Deletes a content entry
// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentDeleteRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;

    explicit ContentDeleteRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id)
        : channel_id(channel_id), content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateRequest — Updates a content entry
// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentUpdateRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateContentRequest body;

    explicit ContentUpdateRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateContentRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileLocationRequest — Updates the file location for a content entry
// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation
struct ContentUpdateFileLocationRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateFileLocationRequest body;

    explicit ContentUpdateFileLocationRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateFileLocationRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateShareCodeRequest — Updates the sharecode for a content entry
// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode
struct ContentUpdateShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateContentShareCodeRequest body;

    explicit ContentUpdateShareCodeRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateContentShareCodeRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateUploadUrlRequest — Generates an upload URL for a content entry
// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl
struct ContentGenerateUploadUrlRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsGenerateContentUploadURLRequest body;

    explicit ContentGenerateUploadUrlRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsGenerateContentUploadURLRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetUserRequest — Lists content created by a user
// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents
struct ContentGetUserRequest {
    // Required fields
    std::string user_id;

    explicit ContentGetUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ContentUpdateScreenshotsRequest — Updates screenshots for a content entry
// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
struct ContentUpdateScreenshotsRequest {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateScreenshotRequest body;

    explicit ContentUpdateScreenshotsRequest(std::string const& content_id, std::string const& user_id, models::ModelsUpdateScreenshotRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateScreenshotUploadUrlRequest — Creates screenshot upload URLs for a content entry
// POST /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
struct ContentGenerateScreenshotUploadUrlRequest {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsCreateScreenshotRequest body;

    explicit ContentGenerateScreenshotUploadUrlRequest(std::string const& content_id, std::string const& user_id, models::ModelsCreateScreenshotRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteScreenshotRequest — Deletes a screenshot from a content entry
// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}
struct ContentDeleteScreenshotRequest {
    // Required fields
    std::string content_id;
    std::string screenshot_id;
    std::string user_id;

    explicit ContentDeleteScreenshotRequest(std::string const& content_id, std::string const& screenshot_id, std::string const& user_id)
        : content_id(content_id), screenshot_id(screenshot_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentResource handles public-scoped content operations.
class ContentResource {
public:
    explicit ContentResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ContentResource(ContentResource const&) = delete;
    ContentResource(ContentResource&&) = default;
    auto operator=(ContentResource const&) -> ContentResource& = delete;
    auto operator=(ContentResource&&) -> ContentResource& = default;
    ~ContentResource() = default;

    /// list_channel_v1 — Searches contents within a channel
    ///
    /// Lists UGC content in the specified channel. Supports advanced tag filtering with `&` (AND) and `|` (OR) operators and parentheses for priority; for example, `tags=red&(animal|wild)`. AND takes precedence over OR when parentheses are absent. Operands may be alphanumeric, underscore `_`, or dash `-`; operators are `&`, `|`, `(`, `)`. Tag values must be URL-encoded. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to search within.
    /// - `namespace`: Game namespace
    /// - `creator`: Creator name
    /// - `ishidden`: Set to true to list only hidden contents, false to list only non-hidden contents
    /// - `isofficial`: Filter only official contents (boolean)
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: name,download,like,date,updatedTime. default=date
    /// - `subtype`: Content subtype
    /// - `tags`: Content tag. max number of tags: -1 tags (-1 means unlimited).
    /// - `type`: Content type
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/channels/{channelId}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list_channel() instead. This is API v1, an older version kept for compatibility.")]] auto list_channel_v1(
        ContentListChannelV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/channels/{channelId}/contents");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.creator.has_value())
                builder = builder.with_query_param("creator", req.creator.value());
            if (req.ishidden.has_value())
                builder = builder.with_query_param("ishidden", req.ishidden.value());
            if (req.isofficial.has_value())
                builder = builder.with_query_param("isofficial", req.isofficial.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            if (req.subtype.has_value())
                builder = builder.with_query_param("subtype", req.subtype.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_v1 — Searches contents in a namespace
    ///
    /// Lists UGC content in the namespace. Accessible without a token or with a valid user token. Supports advanced tag filtering with `&` (AND) and `|` (OR) operators and parentheses for priority; for example, `tags=red&(animal|wild)`. AND takes precedence over OR when parentheses are absent. Operands may be alphanumeric, underscore `_`, or dash `-`; operators are `&`, `|`, `(`, `)`. Tag values must be URL-encoded. Use `limit` and `offset` to paginate results.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `creator`: Creator name
    /// - `ishidden`: Set to true to list only hidden contents, false to list only non-hidden contents
    /// - `isofficial`: Filter only official contents (boolean)
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: name,download,like,date,updatedTime. default=date
    /// - `subtype`: Content subtype
    /// - `tags`: Content tag. max number of tags: -1 tags (-1 means unlimited).
    /// - `type`: Content type
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        ContentListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.creator.has_value())
                builder = builder.with_query_param("creator", req.creator.value());
            if (req.ishidden.has_value())
                builder = builder.with_query_param("ishidden", req.ishidden.value());
            if (req.isofficial.has_value())
                builder = builder.with_query_param("isofficial", req.isofficial.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            if (req.subtype.has_value())
                builder = builder.with_query_param("subtype", req.subtype.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_v1 — Retrieves content entries by ID
    ///
    /// Retrieves up to 100 content entries by content ID. Accessible without a token or with a valid user token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/contents/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_v1(
        ContentBulkGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponseV1>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_share_code_v1 — Retrieves content entries by share code
    ///
    /// Retrieves up to 100 content entries by share code. Requires a valid user token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/contents/sharecodes/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_by_share_code_v1(
        ContentBulkGetByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/sharecodes/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponseV1>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_share_code_v1 — Retrieves a content entry by its sharecode
    ///
    /// Public user can access without token or if token specified, requires valid user token
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `shareCode`: Content sharecode
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents/sharecodes/{shareCode}
    [[nodiscard]] [[deprecated("Deprecated: use get_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto get_by_share_code_v1(
        ContentGetByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v1 — Retrieves a content entry by ID
    ///
    /// Public user can access without token or if token specified, requires valid user token
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents/{contentId}
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v1, an older version kept for compatibility.")]] auto get_v1(
        ContentGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_preview — Retrieves the preview for a content entry
    ///
    /// Retrieves the preview for a UGC content entry. Preview is a legacy feature; use Screenshots for a better content preview experience.
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/contents/{contentId}/preview
    [[nodiscard]] auto get_preview(
        ContentGetPreviewRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetContentPreviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetContentPreviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/contents/{contentId}/preview");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetContentPreviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create_s3 — Uploads UGC content to S3 for a user's channel
    ///
    /// Uploads UGC content to S3 for a user's channel. All fields except `payload`, `preview`, `tags`, `contentType`, and `customAttributes` are mandatory. The `contentType` field sets the Content-Type header for the S3 pre-signed URL upload; if omitted, the service uses `fileExtension`.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3
    [[nodiscard]] auto create_s3(
        ContentCreateS3Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_by_share_code_v1 — Updates UGC content in S3 by sharecode
    ///
    /// Updates UGC content in S3 for a user's channel, identified by share code. All fields except `payload`, `preview`, `tags`, `contentType`, `updateContentFile`, `customAttributes`, and `shareCode` are mandatory. The `contentType` field sets the Content-Type header for the S3 pre-signed URL upload; if omitted, the service uses `fileExtension`. To update the content file, set `updateContentFile` to `true` and use the URL in `payloadURL.url` from the response.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
    [[nodiscard]] [[deprecated("Deprecated: use update_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto update_by_share_code_v1(
        ContentUpdateByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file — Updates UGC content in S3 for a user's channel
    ///
    /// Updates UGC content in S3 for a user's channel, identified by content ID. All fields except `payload`, `preview`, `tags`, `contentType`, `updateContentFile`, and `customAttributes` are mandatory. The `contentType` field sets the Content-Type header for the S3 pre-signed URL upload; if omitted, the service uses `fileExtension`. To update the content file, set `updateContentFile` to `true` and use the URL in `payloadURL.url` from the response.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}
    [[nodiscard]] auto update_file(
        ContentUpdateFileRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_by_share_code_v1 — Deletes a content entry by sharecode
    ///
    /// Deletes a content entry for a user, identified by share code.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
    [[nodiscard]] [[deprecated("Deprecated: use delete_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto delete_by_share_code_v1(
        ContentDeleteByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// delete_v1 — Deletes a content entry for a user
    ///
    /// Deletes a content entry for a user, identified by content ID.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        ContentDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update_share_code_v1 — Updates the sharecode for a content entry
    ///
    /// Modifies the sharecode of a content entry. The shareCode must be at most 7 characters and may only contain: abcdefhkpqrstuxyz.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT:SHARECODE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode
    [[nodiscard]] [[deprecated("Deprecated: use update_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto update_share_code_v1(
        ContentUpdateShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user_v1 — Lists content created by a user
    ///
    /// Lists UGC contents created by a user. Supports offset-based pagination using the offset and limit parameters. Accessible without a token; authenticated requests require read permission.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents
    [[nodiscard]] [[deprecated("Deprecated: use get_user() instead. This is API v1, an older version kept for compatibility.")]] auto get_user_v1(
        ContentGetUserV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_screenshots_v1 — Updates screenshots for a content entry
    ///
    /// Updates screenshots for a content entry. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
    [[nodiscard]] [[deprecated("Deprecated: use update_screenshots() instead. This is API v1, an older version kept for compatibility.")]] auto update_screenshots_v1(
        ContentUpdateScreenshotsV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url_v1 — Uploads screenshots for a content entry
    ///
    /// Uploads screenshots for a content entry. All fields except `contentType` are mandatory. The `contentType` field sets the Content-Type header for the pre-signed URL upload; if omitted, the service uses `fileExtension`. Supported file extensions: `pjp`, `jpg`, `jpeg`, `jfif`, `bmp`, `png`. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
    [[nodiscard]] [[deprecated("Deprecated: use generate_upload_url() instead. This is API v1, an older version kept for compatibility.")]] auto generate_upload_url_v1(
        ContentGenerateUploadUrlV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_screenshot_v1 — Deletes a screenshot from a content entry
    ///
    /// Delete existing screenshot from a content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `screenshotId`: Unique identifier for the screenshot.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_screenshot() instead. This is API v1, an older version kept for compatibility.")]] auto delete_screenshot_v1(
        ContentDeleteScreenshotV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("screenshotId", req.screenshot_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_channel — Lists content in a channel
    ///
    /// Lists content entries in a channel. Supports offset-based pagination using the offset and limit parameters. Accessible without a token; authenticated requests require a valid user token.
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Available values: 				- *createdTime* 				- *createdTime:desc* 				- *createdTime:asc* 				- *updatedTime* 				- *updatedTime:desc* 				- *updatedTime:asc*
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/channels/{channelId}/contents
    [[nodiscard]] auto list_channel(
        ContentListChannelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/channels/{channelId}/contents");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists public content in the namespace
    ///
    /// Lists public content across the namespace. Supports offset-based pagination using offset and limit. For advanced tag filtering, use & for AND, | for OR, and ( ) for grouping. Operator precedence: AND > OR. Allowed operand characters: alphanumeric, underscore, and dash. Tag values must be URL-encoded.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isOfficial`: Filter by is official
    /// - `limit`: Number of results to return
    /// - `name`: Filter by content name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order of query result available value:  - *createdTime* - *createdTime:desc* - *createdTime:asc* - *download* - *download:desc*  - *download:asc* - *name*  - *name:desc*  - *name:asc* - *updatedTime* - *updatedTime:desc*  - *updatedTime:asc*
    /// - `subType`: Filter by content subType
    /// - `tags`: Content tag. max number of tags: -1 tags (-1 means unlimited).
    /// - `type`: Filter by content type
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/contents
    [[nodiscard]] auto list(
        ContentListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_official.has_value())
                builder = builder.with_query_param("isOfficial", req.is_official.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sub_type.has_value())
                builder = builder.with_query_param("subType", req.sub_type.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves content entries by ID
    ///
    /// Retrieves up to 100 content entries per request. Accessible without authentication; authenticated requests require a valid user token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/public/namespaces/{namespace}/contents/bulk
    [[nodiscard]] auto bulk_get(
        ContentBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_share_code — Retrieves content entries by share code
    ///
    /// Retrieves up to 100 content entries by sharecode per request. Requires a valid user token.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/public/namespaces/{namespace}/contents/sharecodes/bulk
    [[nodiscard]] auto bulk_get_by_share_code(
        ContentBulkGetByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/sharecodes/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_share_code — Retrieves content by sharecode
    ///
    /// Public user can access without token or if token specified, requires valid user token
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `shareCode`: Content sharecode
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/contents/sharecodes/{shareCode}
    [[nodiscard]] auto get_by_share_code(
        ContentGetByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a content entry by ID
    ///
    /// Public user can access without token or if token specified, requires valid user token
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/contents/{contentId}
    [[nodiscard]] auto get(
        ContentGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates content in a user's channel
    ///
    /// Create a new content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents
    [[nodiscard]] auto create(
        ContentCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_by_share_code — Updates UGC content in S3 by sharecode
    ///
    /// Update content by share code
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
    [[nodiscard]] auto update_by_share_code(
        ContentUpdateByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_by_share_code — Deletes content by sharecode
    ///
    /// Delete existing content by share code
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
    [[nodiscard]] auto delete_by_share_code(
        ContentDeleteByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// delete — Deletes a content entry
    ///
    /// Delete existing content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto delete_(
        ContentDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update — Updates a content entry
    ///
    /// Update existing content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto update(
        ContentUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file_location — Updates the file location for a content entry
    ///
    /// Commits the content file upload after generating an upload URL, updating the file location for the content entry.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation
    [[nodiscard]] auto update_file_location(
        ContentUpdateFileLocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_share_code — Updates the sharecode for a content entry
    ///
    /// Modifies the share code for a content entry. The operation requires explicit permission and defaults to disabled. The share code must be at most 7 characters, using only: abcdefhkpqrstuxyz.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT:SHARECODE [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode
    [[nodiscard]] auto update_share_code(
        ContentUpdateShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/sharecode");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Generates an upload URL for a content entry
    ///
    /// Generate content upload URL
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl
    [[nodiscard]] auto generate_upload_url(
        ContentGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGenerateContentUploadURLResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_user — Lists content created by a user
    ///
    /// Lists content created by a user. Accessible without authentication; authenticated requests require a valid user token. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Available values: 			- *createdTime* 			- *createdTime:desc* 			- *createdTime:asc*
    ///
    /// GET /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents
    [[nodiscard]] auto get_user(
        ContentGetUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_screenshots — Updates screenshots for a content entry
    ///
    /// Updates the screenshot metadata for a content entry. The description field accepts up to 1024 characters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
    [[nodiscard]] auto update_screenshots(
        ContentUpdateScreenshotsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_screenshot_upload_url — Creates screenshot upload URLs for a content entry
    ///
    /// Creates upload URLs for screenshots of a content entry. Omit *contentType* to let *fileExtension* determine the format. Supported extensions: pjp, jpg, jpeg, jfif, bmp, png. The description field accepts up to 1024 characters.
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// POST /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots
    [[nodiscard]] auto generate_screenshot_upload_url(
        ContentGenerateScreenshotUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_screenshot — Deletes a screenshot from a content entry
    ///
    /// Delete screenshot from a content
    ///
    /// Required permission: NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `screenshotId`: Unique identifier for the screenshot.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}
    [[nodiscard]] auto delete_screenshot(
        ContentDeleteScreenshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/public/namespaces/{namespace}/users/{userId}/contents/{contentId}/screenshots/{screenshotId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("screenshotId", req.screenshot_id);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

namespace admin {

// ContentGenerateFileUploadUrlRequest — Uploads UGC content to S3 for a channel
// POST /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3
struct ContentGenerateFileUploadUrlRequest {
    // Required fields
    std::string channel_id;
    models::ModelsCreateContentRequestS3 body;

    explicit ContentGenerateFileUploadUrlRequest(std::string const& channel_id, models::ModelsCreateContentRequestS3 const& body)
        : channel_id(channel_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileRequest — Updates UGC content in S3 for a channel
// PUT /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3/{contentId}
struct ContentUpdateFileRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    models::ModelsAdminUpdateContentRequestV1 body;

    explicit ContentUpdateFileRequest(std::string const& channel_id, std::string const& content_id, models::ModelsAdminUpdateContentRequestV1 const& body)
        : channel_id(channel_id), content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentSearchChannelRequest — Searches contents within a channel
// GET /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/search
struct ContentSearchChannelRequest {
    // Required fields
    std::string channel_id;

    explicit ContentSearchChannelRequest(std::string const& channel_id)
        : channel_id(channel_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> creator;
    std::optional<std::string> ishidden;
    std::optional<std::string> isofficial;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
    std::optional<std::string> subtype;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// ContentDeleteV1Request — Deletes a content entry from a channel
// DELETE /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
struct ContentDeleteV1Request {
    // Required fields
    std::string channel_id;
    std::string content_id;

    explicit ContentDeleteV1Request(std::string const& channel_id, std::string const& content_id)
        : channel_id(channel_id), content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListV1Request — Lists user-generated contents in a namespace
// GET /ugc/v1/admin/namespaces/{namespace}/contents
struct ContentListV1Request {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ContentBulkGetV1Request — Retrieves content entries by ID
// POST /ugc/v1/admin/namespaces/{namespace}/contents/bulk
struct ContentBulkGetV1Request {
    // Required fields
    models::ModelsAdminGetContentBulkRequest body;

    explicit ContentBulkGetV1Request(models::ModelsAdminGetContentBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentSearchRequest — Searches contents in a namespace
// GET /ugc/v1/admin/namespaces/{namespace}/contents/search
struct ContentSearchRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<std::string> creator;
    std::optional<std::string> ishidden;
    std::optional<std::string> isofficial;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> orderby;
    std::optional<std::string> sortby;
    std::optional<std::string> subtype;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
    std::optional<std::string> user_id;
};

// ContentBulkGetByShareCodeV1Request — Retrieves content entries by share code
// POST /ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/bulk
struct ContentBulkGetByShareCodeV1Request {
    // Required fields
    models::ModelsGetContentBulkByShareCodesRequest body;

    explicit ContentBulkGetByShareCodeV1Request(models::ModelsGetContentBulkByShareCodesRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetByShareCodeV1Request — Retrieves a content entry by its sharecode
// GET /ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}
struct ContentGetByShareCodeV1Request {
    // Required fields
    std::string share_code;

    explicit ContentGetByShareCodeV1Request(std::string const& share_code)
        : share_code(share_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetV1Request — Retrieves a content entry by ID
// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}
struct ContentGetV1Request {
    // Required fields
    std::string content_id;

    explicit ContentGetV1Request(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetPreviewRequest — Retrieves the preview for a content entry
// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/preview
struct ContentGetPreviewRequest {
    // Required fields
    std::string content_id;

    explicit ContentGetPreviewRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentRollbackV1Request — Restores a content entry to a previous file version
// PUT /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}
struct ContentRollbackV1Request {
    // Required fields
    std::string content_id;
    std::string version_id;

    explicit ContentRollbackV1Request(std::string const& content_id, std::string const& version_id)
        : content_id(content_id), version_id(version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateScreenshotsV1Request — Updates screenshots for a content entry
// PUT /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots
struct ContentUpdateScreenshotsV1Request {
    // Required fields
    std::string content_id;
    models::ModelsUpdateScreenshotRequest body;

    explicit ContentUpdateScreenshotsV1Request(std::string const& content_id, models::ModelsUpdateScreenshotRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateScreenshotUploadUrlV1Request — Uploads screenshots for a content entry
// POST /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots
struct ContentGenerateScreenshotUploadUrlV1Request {
    // Required fields
    std::string content_id;
    models::ModelsCreateScreenshotRequest body;

    explicit ContentGenerateScreenshotUploadUrlV1Request(std::string const& content_id, models::ModelsCreateScreenshotRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteScreenshotV1Request — Deletes a screenshot from a content entry
// DELETE /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}
struct ContentDeleteScreenshotV1Request {
    // Required fields
    std::string content_id;
    std::string screenshot_id;

    explicit ContentDeleteScreenshotV1Request(std::string const& content_id, std::string const& screenshot_id)
        : content_id(content_id), screenshot_id(screenshot_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListVersionsV1Request — Lists file versions for a content entry
// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/versions
struct ContentListVersionsV1Request {
    // Required fields
    std::string content_id;

    explicit ContentListVersionsV1Request(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileByShareCodeRequest — Updates UGC content in S3 by sharecode
// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
struct ContentUpdateFileByShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;
    models::ModelsAdminUpdateContentRequestV1 body;

    explicit ContentUpdateFileByShareCodeRequest(std::string const& channel_id, std::string const& share_code, std::string const& user_id, models::ModelsAdminUpdateContentRequestV1 const& body)
        : channel_id(channel_id), share_code(share_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileUserRequest — Updates UGC content in S3 for a user's channel
// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}
struct ContentUpdateFileUserRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsAdminUpdateContentRequestV1 body;

    explicit ContentUpdateFileUserRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsAdminUpdateContentRequestV1 const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteByShareCodeV1Request — Deletes a content entry by sharecode
// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
struct ContentDeleteByShareCodeV1Request {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;

    explicit ContentDeleteByShareCodeV1Request(std::string const& channel_id, std::string const& share_code, std::string const& user_id)
        : channel_id(channel_id), share_code(share_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteUserV1Request — Deletes a content entry by ID
// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentDeleteUserV1Request {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;

    explicit ContentDeleteUserV1Request(std::string const& channel_id, std::string const& content_id, std::string const& user_id)
        : channel_id(channel_id), content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListUserV1Request — Lists user-generated contents for a specific user
// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents
struct ContentListUserV1Request {
    // Required fields
    std::string user_id;

    explicit ContentListUserV1Request(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
};

// ContentUpdateVisibilityV1Request — Updates the hidden status of a user's content
// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide
struct ContentUpdateVisibilityV1Request {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsHideContentRequest body;

    explicit ContentUpdateVisibilityV1Request(std::string const& content_id, std::string const& user_id, models::ModelsHideContentRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListChannelRequest — Lists official content in a channel
// GET /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents
struct ContentListChannelRequest {
    // Required fields
    std::string channel_id;

    explicit ContentListChannelRequest(std::string const& channel_id)
        : channel_id(channel_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ContentCreateRequest — Creates official content in a channel
// POST /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents
struct ContentCreateRequest {
    // Required fields
    std::string channel_id;
    models::ModelsAdminContentRequest body;

    explicit ContentCreateRequest(std::string const& channel_id, models::ModelsAdminContentRequest const& body)
        : channel_id(channel_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteRequest — Deletes an official content entry
// DELETE /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
struct ContentDeleteRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;

    explicit ContentDeleteRequest(std::string const& channel_id, std::string const& content_id)
        : channel_id(channel_id), content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateRequest — Updates an official content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
struct ContentUpdateRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    models::ModelsAdminUpdateContentRequest body;

    explicit ContentUpdateRequest(std::string const& channel_id, std::string const& content_id, models::ModelsAdminUpdateContentRequest const& body)
        : channel_id(channel_id), content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentCopyRequest — Copies a content entry to another channel
// POST /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/copy
struct ContentCopyRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    models::ModelsCopyContentRequest body;

    explicit ContentCopyRequest(std::string const& channel_id, std::string const& content_id, models::ModelsCopyContentRequest const& body)
        : channel_id(channel_id), content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileLocationRequest — Updates the file location for an official content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/fileLocation
struct ContentUpdateFileLocationRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    models::ModelsUpdateFileLocationRequest body;

    explicit ContentUpdateFileLocationRequest(std::string const& channel_id, std::string const& content_id, models::ModelsUpdateFileLocationRequest const& body)
        : channel_id(channel_id), content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateUploadUrlRequest — Generates an upload URL for an official content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/uploadUrl
struct ContentGenerateUploadUrlRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    models::ModelsGenerateContentUploadURLRequest body;

    explicit ContentGenerateUploadUrlRequest(std::string const& channel_id, std::string const& content_id, models::ModelsGenerateContentUploadURLRequest const& body)
        : channel_id(channel_id), content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListRequest — Lists official content in the namespace
// GET /ugc/v2/admin/namespaces/{namespace}/contents
struct ContentListRequest {
    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<bool> is_official;
    std::optional<int64_t> limit;
    std::optional<std::string> name;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
    std::optional<std::string> sub_type;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> type;
};

// ContentBulkGetRequest — Retrieves content entries by ID
// POST /ugc/v2/admin/namespaces/{namespace}/contents/bulk
struct ContentBulkGetRequest {
    // Required fields
    models::ModelsAdminGetContentBulkRequest body;

    explicit ContentBulkGetRequest(models::ModelsAdminGetContentBulkRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentBulkGetByShareCodeRequest — Retrieves content entries by share code
// POST /ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/bulk
struct ContentBulkGetByShareCodeRequest {
    // Required fields
    models::ModelsGetContentBulkByShareCodesRequest body;

    explicit ContentBulkGetByShareCodeRequest(models::ModelsGetContentBulkByShareCodesRequest const& body)
        : body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetByShareCodeRequest — Retrieves content by sharecode
// GET /ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}
struct ContentGetByShareCodeRequest {
    // Required fields
    std::string share_code;

    explicit ContentGetByShareCodeRequest(std::string const& share_code)
        : share_code(share_code) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGetRequest — Retrieves a content entry by ID
// GET /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}
struct ContentGetRequest {
    // Required fields
    std::string content_id;

    explicit ContentGetRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentRollbackRequest — Restores a content entry to a specific file version
// PUT /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}
struct ContentRollbackRequest {
    // Required fields
    std::string content_id;
    std::string version_id;

    explicit ContentRollbackRequest(std::string const& content_id, std::string const& version_id)
        : content_id(content_id), version_id(version_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateScreenshotsRequest — Updates screenshots for an official content entry
// PUT /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots
struct ContentUpdateScreenshotsRequest {
    // Required fields
    std::string content_id;
    models::ModelsUpdateScreenshotRequest body;

    explicit ContentUpdateScreenshotsRequest(std::string const& content_id, models::ModelsUpdateScreenshotRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateScreenshotUploadUrlRequest — Uploads screenshots for an official content entry
// POST /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots
struct ContentGenerateScreenshotUploadUrlRequest {
    // Required fields
    std::string content_id;
    models::ModelsCreateScreenshotRequest body;

    explicit ContentGenerateScreenshotUploadUrlRequest(std::string const& content_id, models::ModelsCreateScreenshotRequest const& body)
        : content_id(content_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteScreenshotRequest — Deletes a screenshot from a content entry
// DELETE /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}
struct ContentDeleteScreenshotRequest {
    // Required fields
    std::string content_id;
    std::string screenshot_id;

    explicit ContentDeleteScreenshotRequest(std::string const& content_id, std::string const& screenshot_id)
        : content_id(content_id), screenshot_id(screenshot_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListVersionsRequest — Lists file versions for a content entry
// GET /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/versions
struct ContentListVersionsRequest {
    // Required fields
    std::string content_id;

    explicit ContentListVersionsRequest(std::string const& content_id)
        : content_id(content_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateByShareCodeRequest — Updates official content in S3 by sharecode
// PUT /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
struct ContentUpdateByShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;
    models::ModelsAdminUpdateContentRequest body;

    explicit ContentUpdateByShareCodeRequest(std::string const& channel_id, std::string const& share_code, std::string const& user_id, models::ModelsAdminUpdateContentRequest const& body)
        : channel_id(channel_id), share_code(share_code), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteByShareCodeRequest — Deletes an official content entry by sharecode
// DELETE /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
struct ContentDeleteByShareCodeRequest {
    // Required fields
    std::string channel_id;
    std::string share_code;
    std::string user_id;

    explicit ContentDeleteByShareCodeRequest(std::string const& channel_id, std::string const& share_code, std::string const& user_id)
        : channel_id(channel_id), share_code(share_code), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentDeleteUserRequest — Deletes a user content entry
// DELETE /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentDeleteUserRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;

    explicit ContentDeleteUserRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id)
        : channel_id(channel_id), content_id(content_id), user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateUserRequest — Updates a user content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
struct ContentUpdateUserRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsAdminUpdateContentRequest body;

    explicit ContentUpdateUserRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsAdminUpdateContentRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentUpdateFileLocationUserRequest — Updates the file location for a user content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation
struct ContentUpdateFileLocationUserRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsUpdateFileLocationRequest body;

    explicit ContentUpdateFileLocationUserRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsUpdateFileLocationRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentGenerateUserUploadUrlRequest — Generates an upload URL for a user content entry
// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl
struct ContentGenerateUserUploadUrlRequest {
    // Required fields
    std::string channel_id;
    std::string content_id;
    std::string user_id;
    models::ModelsGenerateContentUploadURLRequest body;

    explicit ContentGenerateUserUploadUrlRequest(std::string const& channel_id, std::string const& content_id, std::string const& user_id, models::ModelsGenerateContentUploadURLRequest const& body)
        : channel_id(channel_id), content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentListUserRequest — Lists content created by a user
// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents
struct ContentListUserRequest {
    // Required fields
    std::string user_id;

    explicit ContentListUserRequest(std::string const& user_id)
        : user_id(user_id) {}

    // Optional fields
    std::optional<std::string> namespace_;
    std::optional<int64_t> limit;
    std::optional<int64_t> offset;
    std::optional<std::string> sort_by;
};

// ContentUpdateVisibilityRequest — Sets the visibility of a user content entry
// PUT /ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide
struct ContentUpdateVisibilityRequest {
    // Required fields
    std::string content_id;
    std::string user_id;
    models::ModelsHideContentRequest body;

    explicit ContentUpdateVisibilityRequest(std::string const& content_id, std::string const& user_id, models::ModelsHideContentRequest const& body)
        : content_id(content_id), user_id(user_id), body(body) {}

    // Optional fields
    std::optional<std::string> namespace_;
};

// ContentResource handles admin-scoped content operations.
class ContentResource {
public:
    explicit ContentResource(IAccelByteInstance* sdk) : sdk_(sdk) {}

    ContentResource(ContentResource const&) = delete;
    ContentResource(ContentResource&&) = default;
    auto operator=(ContentResource const&) -> ContentResource& = delete;
    auto operator=(ContentResource&&) -> ContentResource& = default;
    ~ContentResource() = default;

    /// generate_file_upload_url — Uploads UGC content to S3 for a channel
    ///
    /// Uploads UGC content to S3 for the specified channel and creates the content record. The `contentType` field sets the Content-Type header for the S3 presigned upload URL; if omitted, the service uses `fileExtension` instead. The `shareCode`, if provided, must be 7 characters using only `abcdefhkpqrstuxyz`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to upload content to.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3
    [[nodiscard]] auto generate_file_upload_url(
        ContentGenerateFileUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file — Updates UGC content in S3 for a channel
    ///
    /// Updates UGC content in S3 for the specified channel. To replace the content file, set `updateContentFile` to `true` and upload via the URL in `payloadURL.url`. The `contentType` field sets the Content-Type header for the S3 presigned upload URL; if omitted, the service uses `fileExtension`. The `shareCode`, if provided, must be at most 7 characters using only `abcdefhkpqrstuxyz`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `contentId`: Unique identifier of the content to update.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3/{contentId}
    [[nodiscard]] auto update_file(
        ContentUpdateFileRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/s3/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search_channel — Searches contents within a channel
    ///
    /// Searches UGC content within a channel. Supports advanced tag filtering with `&` (AND) and `|` (OR) operators and parentheses for priority; for example, `tags=red&(animal|wild)`. AND takes precedence over OR when parentheses are absent. Operands may be alphanumeric, underscore `_`, or dash `-`; operators are `&`, `|`, `(`, `)`. Tag values must be URL-encoded. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel to search within.
    /// - `namespace`: Game namespace
    /// - `creator`: Creator name
    /// - `ishidden`: Set to true to list only hidden contents, false to list only non-hidden contents
    /// - `isofficial`: Filter only official contents (boolean)
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: name,download,like,date,updatedTime. default=date
    /// - `subtype`: Content subtype
    /// - `tags`: Content tag
    /// - `type`: Content type
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/search
    [[nodiscard]] auto search_channel(
        ContentSearchChannelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/search");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.creator.has_value())
                builder = builder.with_query_param("creator", req.creator.value());
            if (req.ishidden.has_value())
                builder = builder.with_query_param("ishidden", req.ishidden.value());
            if (req.isofficial.has_value())
                builder = builder.with_query_param("isofficial", req.isofficial.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            if (req.subtype.has_value())
                builder = builder.with_query_param("subtype", req.subtype.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_v1 — Deletes a content entry from a channel
    ///
    /// Deletes a content entry from the specified channel, including its associated likes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `contentId`: Unique identifier of the content to delete.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_() instead. This is API v1, an older version kept for compatibility.")]] auto delete_v1(
        ContentDeleteV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_v1 — Lists user-generated contents in a namespace
    ///
    /// Lists UGC entries in the namespace. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list() instead. This is API v1, an older version kept for compatibility.")]] auto list_v1(
        ContentListV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_v1 — Retrieves content entries by ID
    ///
    /// Retrieves up to 100 content entries by their IDs in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/contents/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_v1(
        ContentBulkGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponseV1>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// search — Searches contents in a namespace
    ///
    /// Searches UGC content in the namespace. Supports advanced tag filtering with `&` (AND) and `|` (OR) operators and parentheses for priority; for example, `tags=red&(animal|wild)`. AND takes precedence over OR when parentheses are absent. Operands may be alphanumeric, underscore `_`, or dash `-`; operators are `&`, `|`, `(`, `)`. Tag values must be URL-encoded. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `creator`: Creator name
    /// - `ishidden`: Set to true to list only hidden contents, false to list only non-hidden contents
    /// - `isofficial`: Filter only official contents  (boolean)
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `orderby`: Sorting order: asc, desc. default=desc
    /// - `sortby`: Sorting criteria: name,download,like,date,updatedTime. default=date
    /// - `subtype`: Content subtype
    /// - `tags`: Content tag
    /// - `type`: Content type
    /// - `userId`: AccelByte user ID
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents/search
    [[nodiscard]] auto search(
        ContentSearchRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/search");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.creator.has_value())
                builder = builder.with_query_param("creator", req.creator.value());
            if (req.ishidden.has_value())
                builder = builder.with_query_param("ishidden", req.ishidden.value());
            if (req.isofficial.has_value())
                builder = builder.with_query_param("isofficial", req.isofficial.value());
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.orderby.has_value())
                builder = builder.with_query_param("orderby", req.orderby.value());
            if (req.sortby.has_value())
                builder = builder.with_query_param("sortby", req.sortby.value());
            if (req.subtype.has_value())
                builder = builder.with_query_param("subtype", req.subtype.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            if (req.user_id.has_value())
                builder = builder.with_query_param("userId", req.user_id.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_share_code_v1 — Retrieves content entries by share code
    ///
    /// Retrieves up to 100 content entries by their sharecodes in a single request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/bulk
    [[nodiscard]] [[deprecated("Deprecated: use bulk_get_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto bulk_get_by_share_code_v1(
        ContentBulkGetByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponseV1>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponseV1>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_share_code_v1 — Retrieves a content entry by its sharecode
    ///
    /// Retrieves a UGC content entry using its sharecode.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `shareCode`: Content sharecode
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}
    [[nodiscard]] [[deprecated("Deprecated: use get_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto get_by_share_code_v1(
        ContentGetByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_v1 — Retrieves a content entry by ID
    ///
    /// Retrieves a UGC content entry by its ID.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content to retrieve.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}
    [[nodiscard]] [[deprecated("Deprecated: use get() instead. This is API v1, an older version kept for compatibility.")]] auto get_v1(
        ContentGetV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_preview — Retrieves the preview for a content entry
    ///
    /// Retrieves the preview for a UGC content entry. Preview is a legacy feature; use Screenshots for a better content preview experience.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/preview
    [[nodiscard]] auto get_preview(
        ContentGetPreviewRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGetContentPreviewResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGetContentPreviewResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/preview");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGetContentPreviewResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// rollback_v1 — Restores a content entry to a previous file version
    ///
    /// Rolls back a content entry's file to the specified previous version.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content to roll back.
    /// - `namespace`: Game namespace
    /// - `versionId`: Unique identifier of the version to restore.
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}
    [[nodiscard]] [[deprecated("Deprecated: use rollback() instead. This is API v1, an older version kept for compatibility.")]] auto rollback_v1(
        ContentRollbackV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("versionId", req.version_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_screenshots_v1 — Updates screenshots for a content entry
    ///
    /// Updates screenshots for the specified content. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots
    [[nodiscard]] [[deprecated("Deprecated: use update_screenshots() instead. This is API v1, an older version kept for compatibility.")]] auto update_screenshots_v1(
        ContentUpdateScreenshotsV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_screenshot_upload_url_v1 — Uploads screenshots for a content entry
    ///
    /// Uploads screenshots for the specified content. Provide all fields except `contentType`, which sets the Content-Type header for the presigned upload URL; if omitted, the service uses `fileExtension`. Supported file extensions: `pjp`, `jpg`, `jpeg`, `jfif`, `bmp`, `png`. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content to add screenshots to.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots
    [[nodiscard]] [[deprecated("Deprecated: use generate_screenshot_upload_url() instead. This is API v1, an older version kept for compatibility.")]] auto generate_screenshot_upload_url_v1(
        ContentGenerateScreenshotUploadUrlV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_screenshot_v1 — Deletes a screenshot from a content entry
    ///
    /// Delete existing screenshot from a content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    /// - `screenshotId`: Unique identifier of the screenshot to delete.
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_screenshot() instead. This is API v1, an older version kept for compatibility.")]] auto delete_screenshot_v1(
        ContentDeleteScreenshotV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("screenshotId", req.screenshot_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_versions_v1 — Lists file versions for a content entry
    ///
    /// Lists file versions for the specified content. The service creates a version on content creation and on each update where `updateContentFile` is `true`. Returns only the 10 most recent versions.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/versions
    [[nodiscard]] [[deprecated("Deprecated: use list_versions() instead. This is API v1, an older version kept for compatibility.")]] auto list_versions_v1(
        ContentListVersionsV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListContentVersionsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListContentVersionsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/contents/{contentId}/versions");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListContentVersionsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file_by_share_code — Updates UGC content in S3 by sharecode
    ///
    /// Updates UGC content in S3 identified by its share code. To replace the content file, set `updateContentFile` to `true` and upload via the URL in `payloadURL.url`. The `contentType` field sets the Content-Type header for the S3 presigned upload URL; if omitted, the service uses `fileExtension`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Sharecode identifying the content to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
    [[nodiscard]] auto update_file_by_share_code(
        ContentUpdateFileByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file_user — Updates UGC content in S3 for a user's channel
    ///
    /// Updates UGC content in S3 for the specified user's channel. To replace the content file, set `updateContentFile` to `true` and upload via the URL in `payloadURL.url`. The `contentType` field sets the Content-Type header for the S3 presigned upload URL; if omitted, the service uses `fileExtension`. The `shareCode`, if provided, must be at most 7 characters using only `abcdefhkpqrstuxyz`.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `contentId`: Unique identifier of the content to update.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}
    [[nodiscard]] auto update_file_user(
        ContentUpdateFileUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_by_share_code_v1 — Deletes a content entry by sharecode
    ///
    /// Deletes a content entry identified by its sharecode, including its associated likes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Sharecode of the content to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
    [[nodiscard]] [[deprecated("Deprecated: use delete_by_share_code() instead. This is API v1, an older version kept for compatibility.")]] auto delete_by_share_code_v1(
        ContentDeleteByShareCodeV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// delete_user_v1 — Deletes a content entry by ID
    ///
    /// Deletes a content entry by its ID, including its associated likes.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier of the channel containing the content.
    /// - `contentId`: Unique identifier of the content to delete.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] [[deprecated("Deprecated: use delete_user() instead. This is API v1, an older version kept for compatibility.")]] auto delete_user_v1(
        ContentDeleteUserV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_user_v1 — Lists user-generated contents for a specific user
    ///
    /// Lists UGC entries for the specified user. Use `limit` and `offset` to paginate results.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    ///
    /// GET /ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents
    [[nodiscard]] [[deprecated("Deprecated: use list_user() instead. This is API v1, an older version kept for compatibility.")]] auto list_user_v1(
        ContentListUserV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_visibility_v1 — Updates the hidden status of a user's content
    ///
    /// Updates the hidden status of the specified content, toggling its visibility in listings.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier of the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide
    [[nodiscard]] [[deprecated("Deprecated: use update_visibility() instead. This is API v1, an older version kept for compatibility.")]] auto update_visibility_v1(
        ContentUpdateVisibilityV1Request const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v1/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_channel — Lists official content in a channel
    ///
    /// Lists official content entries in a channel. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `limit`: Number of results to return
    /// - `name`: Content name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Available values: 				- *createdTime* 				- *createdTime:desc* 				- *createdTime:asc* 				- *updatedTime* 				- *updatedTime:desc* 				- *updatedTime:asc*
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents
    [[nodiscard]] auto list_channel(
        ContentListChannelRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// create — Creates official content in a channel
    ///
    /// Create official content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents
    [[nodiscard]] auto create(
        ContentCreateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete — Deletes an official content entry
    ///
    /// Delete existing official content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// DELETE /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto delete_(
        ContentDeleteRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update — Updates an official content entry
    ///
    /// Update existing official content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto update(
        ContentUpdateRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// copy — Copies a content entry to another channel
    ///
    /// Copy existing content from source channel to target channel.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Source channel id
    /// - `contentId`: Source content id
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/copy
    [[nodiscard]] auto copy(
        ContentCopyRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/copy");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file_location — Updates the file location for an official content entry
    ///
    /// Commits the file location for an official content entry after uploading via the generated upload URL.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/fileLocation
    [[nodiscard]] auto update_file_location(
        ContentUpdateFileLocationRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/fileLocation");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_upload_url — Generates an upload URL for an official content entry
    ///
    /// Generate official content upload URL
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/uploadUrl
    [[nodiscard]] auto generate_upload_url(
        ContentGenerateUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/channels/{channelId}/contents/{contentId}/uploadUrl");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGenerateContentUploadURLResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list — Lists official content in the namespace
    ///
    /// Lists all official content across the namespace. Supports offset-based pagination using offset and limit. For advanced tag filtering, use & for AND, | for OR, and ( ) for grouping. Operator precedence: AND > OR. Allowed operand characters: alphanumeric, underscore, and dash. Tag values must be URL-encoded.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `isOfficial`: Filter by is official
    /// - `limit`: Number of results to return
    /// - `name`: Filter by content name
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Sort order of query result available value:  - *createdTime* - *createdTime:desc* - *createdTime:asc* - *download* - *download:desc*  - *download:asc* - *name*  - *name:desc*  - *name:asc* - *updatedTime* - *updatedTime:desc*  - *updatedTime:asc*
    /// - `subType`: Filter by content subType
    /// - `tags`: Content tag
    /// - `type`: Filter by content type
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/contents
    [[nodiscard]] auto list(
        ContentListRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            if (req.is_official.has_value())
                builder = builder.with_query_param("isOfficial", req.is_official.value() ? "true" : "false");
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.name.has_value())
                builder = builder.with_query_param("name", req.name.value());
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            if (req.sub_type.has_value())
                builder = builder.with_query_param("subType", req.sub_type.value());
            if (req.tags.has_value()) {
                std::string joined;
                for (auto const& v : req.tags.value()) {
                    if (!joined.empty())
                        joined += ',';
                    joined += v;
                }
                builder = builder.with_query_param("tags", joined);
            }
            if (req.type.has_value())
                builder = builder.with_query_param("type", req.type.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get — Retrieves content entries by ID
    ///
    /// Retrieves up to 100 content entries per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/contents/bulk
    [[nodiscard]] auto bulk_get(
        ContentBulkGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// bulk_get_by_share_code — Retrieves content entries by share code
    ///
    /// Retrieves up to 100 content entries per request.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/bulk
    [[nodiscard]] auto bulk_get_by_share_code(
        ContentBulkGetByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<std::vector<models::ModelsContentDownloadResponse>, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/bulk");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<std::vector<models::ModelsContentDownloadResponse>>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get_by_share_code — Retrieves content by sharecode
    ///
    /// Get content by share code
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `shareCode`: Content sharecode
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}
    [[nodiscard]] auto get_by_share_code(
        ContentGetByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// get — Retrieves a content entry by ID
    ///
    /// Get content by content ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:*:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}
    [[nodiscard]] auto get(
        ContentGetRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// rollback — Restores a content entry to a specific file version
    ///
    /// Restores a content entry to a specified file version.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `versionId`: Unique identifier for the file version to restore.
    ///
    /// PUT /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}
    [[nodiscard]] auto rollback(
        ContentRollbackRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsContentDownloadResponseV1, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/rollback/{versionId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("versionId", req.version_id);
            builder = builder.with_bearer_token();
            builder = builder.with_content_type("application/json");
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsContentDownloadResponseV1>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_screenshots — Updates screenshots for an official content entry
    ///
    /// Updates screenshots for an official content entry. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// PUT /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots
    [[nodiscard]] auto update_screenshots(
        ContentUpdateScreenshotsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_screenshot_upload_url — Uploads screenshots for an official content entry
    ///
    /// Uploads screenshots for an official content entry. The `contentType` field sets the Content-Type header for upload; if omitted, the service uses `fileExtension`. Supported file extensions: `pjp`, `jpg`, `jpeg`, `jfif`, `bmp`, `png`. Screenshot descriptions must not exceed 1024 characters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [CREATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// POST /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots
    [[nodiscard]] auto generate_screenshot_upload_url(
        ContentGenerateScreenshotUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateScreenshotResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.post(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateScreenshotResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_screenshot — Deletes a screenshot from a content entry
    ///
    /// Delete screenshot from a content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `screenshotId`: Unique identifier for the screenshot.
    ///
    /// DELETE /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}
    [[nodiscard]] auto delete_screenshot(
        ContentDeleteScreenshotRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/screenshots/{screenshotId}");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("screenshotId", req.screenshot_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// list_versions — Lists file versions for a content entry
    ///
    /// Lists file versions for a content entry. The service creates a version each time a user uploads content with `updateContentFile` set to `true`. Returns up to the 10 most recent versions.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/versions
    [[nodiscard]] auto list_versions(
        ContentListVersionsRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsListContentVersionsResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsListContentVersionsResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/contents/{contentId}/versions");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsListContentVersionsResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_by_share_code — Updates official content in S3 by sharecode
    ///
    /// *shareCode* format should follows:
    ///
    /// "Max length: 7
    /// "Available characters: abcdefhkpqrstuxyz
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to update.
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}
    [[nodiscard]] auto update_by_share_code(
        ContentUpdateByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/s3/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// delete_by_share_code — Deletes an official content entry by sharecode
    ///
    /// Delete content by share code
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `namespace`: Game namespace
    /// - `shareCode`: Share code identifying the content to delete.
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}
    [[nodiscard]] auto delete_by_share_code(
        ContentDeleteByShareCodeRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/sharecodes/{shareCode}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("shareCode", req.share_code);
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// delete_user — Deletes a user content entry
    ///
    /// Delete user content by content ID
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [DELETE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// DELETE /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto delete_user(
        ContentDeleteUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<void, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<void, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.http_delete(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            return accelbyte::Expected<void, accelbyte::Error>{};
        });
    }

    /// update_user — Updates a user content entry
    ///
    /// Update existing user content
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}
    [[nodiscard]] auto update_user(
        ContentUpdateUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_file_location_user — Updates the file location for a user content entry
    ///
    /// Commits the file location for a user content entry after uploading via the generated upload URL.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation
    [[nodiscard]] auto update_file_location_user(
        ContentUpdateFileLocationUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsUpdateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/fileLocation");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsUpdateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// generate_user_upload_url — Generates an upload URL for a user content entry
    ///
    /// Generate user content upload URL
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `channelId`: Unique identifier for the channel.
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PATCH /ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl
    [[nodiscard]] auto generate_user_upload_url(
        ContentGenerateUserUploadUrlRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsGenerateContentUploadURLResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.patch(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/channels/{channelId}/contents/{contentId}/uploadUrl");
            builder = builder.with_path_param("channelId", req.channel_id);
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsGenerateContentUploadURLResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// list_user — Lists content created by a user
    ///
    /// Lists content entries created by a user. Supports offset-based pagination using the offset and limit parameters.
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [READ]
    ///
    /// Request fields:
    ///
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    /// - `limit`: Number of results to return
    /// - `offset`: Number of results to skip for pagination
    /// - `sortBy`: Available values: 				- *createdTime* 				- *createdTime:desc* 				- *createdTime:asc*
    ///
    /// GET /ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents
    [[nodiscard]] auto list_user(
        ContentListUserRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsPaginatedContentDownloadResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.get(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents");
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            if (req.limit.has_value())
                builder = builder.with_query_param("limit", std::to_string(req.limit.value()));
            if (req.offset.has_value())
                builder = builder.with_query_param("offset", std::to_string(req.offset.value()));
            if (req.sort_by.has_value())
                builder = builder.with_query_param("sortBy", req.sort_by.value());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsPaginatedContentDownloadResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

    /// update_visibility — Sets the visibility of a user content entry
    ///
    /// Hide/Unhide user's generated contents
    ///
    /// Required permission: ADMIN:NAMESPACE:{namespace}:USER:{userId}:CONTENT [UPDATE]
    ///
    /// Request fields:
    ///
    /// - `contentId`: Unique identifier for the content.
    /// - `namespace`: Game namespace
    /// - `userId`: AccelByte user ID
    ///
    /// PUT /ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide
    [[nodiscard]] auto update_visibility(
        ContentUpdateVisibilityRequest const& req,
        std::launch policy = std::launch::async) -> std::future<accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error>>
    {
        return std::async(policy, [this, req, policy]() -> accelbyte::Expected<models::ModelsCreateContentResponse, accelbyte::Error> {
            auto builder = sdk_->raw();
            builder = builder.put(sdk_->get_config()->get_base_url() + "/ugc/v2/admin/namespaces/{namespace}/users/{userId}/contents/{contentId}/hide");
            builder = builder.with_path_param("contentId", req.content_id);
            builder = builder.with_path_param("namespace", req.namespace_.has_value() ? req.namespace_.value() : sdk_->get_config()->get_namespace());
            builder = builder.with_path_param("userId", req.user_id);
            builder = builder.with_bearer_token();
            builder = builder.with_json_body(nlohmann::json(req.body).dump());
            builder = builder.accepts("application/json");
            auto result = builder.execute(policy).get();
            if (auto* err = std::get_if<accelbyte::Error>(&result))
                return accelbyte::unexpected(*err);
            auto& resp = std::get<accelbyte::HttpResponse>(result);
            if (resp.status_code >= 400)
                return accelbyte::unexpected(accelbyte::make_http_error(resp));
            try {
                return nlohmann::json::parse(resp.body).get<models::ModelsCreateContentResponse>();
            } catch (std::exception const& e) {
                return accelbyte::unexpected(accelbyte::make_parse_error(e.what(), resp.status_code, resp.body, resp.method, resp.url));
            }
        });
    }

private:
    IAccelByteInstance* sdk_{nullptr};
};

} // namespace admin

} // namespace accelbyte::ugc

#endif // !ACCELBYTE_UGC_CONTENT_RESOURCE_H_