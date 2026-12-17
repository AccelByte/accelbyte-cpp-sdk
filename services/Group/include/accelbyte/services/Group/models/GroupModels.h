// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_GROUP_MODELS_H_
#define ACCELBYTE_GROUP_MODELS_H_

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace accelbyte::group::models {

/// Request body for assigning a member role, containing the target user's ID.
struct ModelsAssignRoleToMemberRequest {
    /// Unique identifier for the user to assign the role to.
    std::string user_id;
};
/// Response returned after successfully cancelling a group invitation.
struct ModelsCancelInvitationGroupResponse {
    /// Unique identifier for the group whose invitation the operation cancelled.
    std::string group_id;
    /// Unique identifier for the user whose invitation the operation cancelled.
    std::string user_id;
};
/// Request body for retrieving a list of groups by their IDs.
struct ModelsGetGroupListRequest {
    /// List of group IDs to retrieve.
    std::vector<std::string> group_i_ds;
};
/// Group membership details for a specific user, including their roles and join timestamp.
struct ModelsGetUserGroupInformationResponse {
    /// Unique identifier for the group.
    std::string group_id;
    /// Timestamp when the user joined the group. Format: ISO 8601 (RFC 3339).
    std::string joined_at;
    /// List of role IDs assigned to the user within this group.
    std::vector<std::string> member_role_id;
    /// Current membership status of the user in the group.
    std::optional<std::string> status;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Basic group member information including the user's ID and assigned roles.
struct ModelsGroupMember {
    /// List of role IDs assigned to this member.
    std::vector<std::string> member_role_id;
    /// Unique identifier for the group member.
    std::string user_id;
};
using ModelsGroupRuleGroupCustomRule = nlohmann::json;
using ModelsGroupRuleResponseV1GroupCustomRule = nlohmann::json;
/// Response returned after a user joins or requests to join a group.
struct ModelsJoinGroupResponse {
    /// Unique identifier for the group.
    std::string group_id;
    /// Membership status of the user after the join operation.
    std::string status;
    /// Unique identifier for the user.
    std::string user_id;
};
/// Response after removing a member from the group.
struct ModelsKickGroupMemberResponse {
    /// Unique identifier for the group.
    std::string group_id;
    /// Unique identifier for the user removed from the group.
    std::string kicked_user_id;
};
/// Response returned after a user leaves a group.
struct ModelsLeaveGroupResponse {
    /// Unique identifier for the group the user left.
    std::string group_id;
    /// Unique identifier for the user who left the group.
    std::string user_id;
};
/// Response returned after a user submits a join request or receives an invitation.
struct ModelsMemberRequestGroupResponse {
    /// Unique identifier for the group.
    std::string group_id;
    /// Unique identifier for the requesting or invited user.
    std::string user_id;
};
/// Details of a group membership request, including the user, group, and request type.
struct ModelsMemberRequestResponse {
    /// Unique identifier for the group.
    std::string group_id;
    /// Type of membership request, indicating whether the user joined or received an invitation.
    std::string request_type;
    /// Unique identifier for the requesting or invited user.
    std::string user_id;
};
/// Pagination cursors for navigating through result sets.
struct ModelsPagination {
    /// Cursor pointing to the first page of results.
    std::string first;
    /// Cursor pointing to the last page of results.
    std::string last;
    /// Cursor for retrieving the next page of results.
    std::string next;
    /// Cursor for retrieving the previous page of results.
    std::string previous;
};
/// Request body for removing a member role from a user.
struct ModelsRemoveRoleFromMemberRequest {
    /// Unique identifier for the user to remove the role from.
    std::string user_id;
};
/// Permission entry for a member role, specifying a resource and the allowed actions.
struct ModelsRolePermission {
    /// Bitmask integer representing the allowed actions on the resource.
    int32_t action;
    /// Name of the resource this permission applies to.
    std::string resource_name;
};
/// Rule criterion specifying an attribute, comparison operator, and threshold value.
struct ModelsRuleInformation {
    /// Name of the attribute to evaluate, such as a stat or progression field.
    std::string rule_attribute;
    /// Comparison operator for evaluating the attribute. Valid values: EQUAL, MAXIMUM, MINIMUM.
    std::string rule_criteria;
    /// Attribute comparison threshold.
    double rule_value;
};
/// Request body for updating an existing group configuration.
struct ModelsUpdateGroupConfigurationRequest {
    /// Updated human-readable description of the group configuration.
    std::string description;
    /// Updated maximum number of members a group can have when using this configuration.
    int32_t group_max_member;
    /// Updated display name for this group configuration template.
    std::string name;
};
/// Request body for updating the custom attributes of a group.
struct ModelsUpdateGroupCustomAttributesRequest {
    /// Updated custom key-value attributes for the group.
    std::map<std::string, nlohmann::json> custom_attributes;
};
/// Request body for updating the custom rule of a group.
struct ModelsUpdateGroupCustomRuleRequest {
    /// Updated custom rule data for the group, stored as a free-form JSON object.
    std::map<std::string, nlohmann::json> group_custom_rule;
};
using ModelsUpdateGroupRequestV1CustomAttributes = nlohmann::json;
/// Request body for renaming a member role.
struct ModelsUpdateMemberRoleRequest {
    /// Updated display name for the member role.
    std::string member_role_name;
};
/// Response returned after inviting a user to join a group.
struct ModelsUserInvitationResponse {
    /// Unique identifier for the group that received the invitation.
    std::string group_id;
    /// Unique identifier for the invited user.
    std::string user_id;
};
/// Standard error response returned when a request fails.
struct ResponseErrorResponse {
    /// Numeric code identifying the type of error.
    int32_t error_code;
    /// Human-readable message describing the error.
    std::string error_message;
};
/// Paginated list of group member details.
struct ModelsGetGroupMemberListResponse {
    /// List of group member information objects for the current page.
    std::vector<models::ModelsGetUserGroupInformationResponse> data;
    models::ModelsPagination paging;
};
/// Paginated list of join requests for a group.
struct ModelsGetMemberRequestsListResponse {
    /// List of join request details for the current page.
    std::vector<models::ModelsMemberRequestResponse> data;
    models::ModelsPagination paging;
};
/// Request body for creating a new custom member role within a group configuration.
struct ModelsCreateMemberRoleRequest {
    /// Display name for the member role.
    std::string member_role_name;
    /// List of permissions granted to members assigned this role.
    std::vector<models::ModelsRolePermission> member_role_permissions;
};
/// Member role details including its name and permissions.
struct ModelsMemberRoleResponse {
    /// Unique identifier for the member role.
    std::string member_role_id;
    /// Display name of the member role.
    std::string member_role_name;
    /// List of permissions granted to members assigned this role.
    std::vector<models::ModelsRolePermission> member_role_permissions;
};
/// Request body for updating the permissions of a member role.
struct ModelsUpdateMemberRolePermissionsRequest {
    /// Updated list of permissions for the member role.
    std::vector<models::ModelsRolePermission> member_role_permissions;
};
/// Rule for a group configuration, specifying which action it applies to and its evaluation criteria.
struct ModelsRule {
    /// Action this rule applies to. Valid values: createGroup, joinGroup.
    std::string allowed_action;
    /// List of criteria that define this rule.
    std::vector<models::ModelsRuleInformation> rule_detail;
};
/// Rule entry returned in a group configuration response.
struct ModelsRuleResponse {
    /// Action this rule applies to. Valid values: createGroup, joinGroup.
    std::string allowed_action;
    /// List of criteria that define this rule.
    std::vector<models::ModelsRuleInformation> rule_detail;
};
/// Request body for updating the global rules of a group configuration.
struct ModelsUpdateGroupConfigurationGlobalRulesRequest {
    /// Updated list of rule criteria for the global rule.
    std::vector<models::ModelsRuleInformation> rule_detail;
};
/// Request body for updating a predefined rule for a group.
struct ModelsUpdateGroupPredefinedRuleRequest {
    /// Updated list of rule criteria for the predefined rule.
    std::vector<models::ModelsRuleInformation> rule_detail;
};
/// Request body for updating group details.
struct ModelsUpdateGroupRequest {
    models::ModelsUpdateGroupRequestV1CustomAttributes custom_attributes;
    /// Updated human-readable description of the group.
    std::string group_description;
    /// Updated URL or path to the group's icon image.
    std::string group_icon;
    /// Updated display name of the group.
    std::string group_name;
    /// Updated region where the group operates.
    std::string group_region;
    /// Updated access type of the group. Valid values: OPEN, PRIVATE, PUBLIC.
    std::string group_type;
};
/// Paginated list of member roles.
struct ModelsGetMemberRolesListResponse {
    /// List of member role details for the current page.
    std::vector<models::ModelsMemberRoleResponse> data;
    models::ModelsPagination paging;
};
/// Request body for creating a new group configuration template.
struct ModelsCreateGroupConfigurationRequest {
    /// Whether users can join multiple groups using this configuration. Defaults to false when not specified.
    bool allow_multiple;
    /// Short code that uniquely identifies this group configuration template.
    std::string configuration_code;
    /// Human-readable description of this group configuration.
    std::string description;
    /// List of global rules that apply to all groups using this configuration.
    std::vector<models::ModelsRule> global_rules;
    /// Unique identifier for the member role assigned to group administrators.
    std::string group_admin_role_id;
    /// Maximum number of members a group can have when using this configuration.
    int32_t group_max_member;
    /// Unique identifier for the default role assigned to new group members.
    std::string group_member_role_id;
    /// Display name for this group configuration template.
    std::string name;
};
/// Rule set for a group, combining custom rules and predefined configuration rules.
struct ModelsGroupRule {
    models::ModelsGroupRuleGroupCustomRule group_custom_rule;
    /// List of predefined rules inherited from the group configuration.
    std::vector<models::ModelsRule> group_predefined_rules;
};
/// Group configuration details returned after creating or initiating a configuration.
struct ModelsCreateGroupConfigurationResponse {
    /// Whether users can join multiple groups using this configuration.
    bool allow_multiple;
    /// Short code that uniquely identifies this group configuration template.
    std::string configuration_code;
    /// Human-readable description of this group configuration.
    std::string description;
    /// List of global rules applied to all groups using this configuration.
    std::vector<models::ModelsRuleResponse> global_rules;
    /// Unique identifier for the member role assigned to group administrators.
    std::string group_admin_role_id;
    /// Maximum number of members a group can have when using this configuration.
    int32_t group_max_member;
    /// Unique identifier for the default role assigned to new group members.
    std::string group_member_role_id;
    /// Display name for this group configuration template.
    std::string name;
};
/// Group configuration details including rules, member roles, and membership settings.
struct ModelsGetGroupConfigurationResponse {
    /// Whether users can join multiple groups using this configuration.
    bool allow_multiple;
    /// Short code that uniquely identifies this group configuration template.
    std::string configuration_code;
    /// Human-readable description of this group configuration.
    std::string description;
    /// List of global rules applied to all groups using this configuration.
    std::vector<models::ModelsRuleResponse> global_rules;
    /// Unique identifier for the member role assigned to group administrators.
    std::string group_admin_role_id;
    /// Maximum number of members a group can have when using this configuration.
    int32_t group_max_member;
    /// Unique identifier for the default role assigned to new group members.
    std::string group_member_role_id;
    /// Display name for this group configuration template.
    std::string name;
    /// Namespace the group configuration belongs to.
    std::string namespace_;
};
/// Rule set returned in a group response, including custom and predefined rules.
struct ModelsGroupRuleResponse {
    models::ModelsGroupRuleResponseV1GroupCustomRule group_custom_rule;
    /// List of predefined rules included in the group response.
    std::vector<models::ModelsRuleResponse> group_predefined_rules;
};
/// Group configuration details returned after a successful update.
struct ModelsUpdateGroupConfigurationResponse {
    /// Whether users can join multiple groups using this configuration.
    bool allow_multiple;
    /// Short code that uniquely identifies this group configuration template.
    std::string configuration_code;
    /// Human-readable description of this group configuration.
    std::string description;
    /// List of global rules applied to all groups using this configuration.
    std::vector<models::ModelsRuleResponse> global_rules;
    /// Unique identifier for the member role assigned to group administrators.
    std::string group_admin_role_id;
    /// Maximum number of members a group can have when using this configuration.
    int32_t group_max_member;
    /// Unique identifier for the default role assigned to new group members.
    std::string group_member_role_id;
    /// Display name for this group configuration template.
    std::string name;
};
/// Request body for creating a new group.
struct ModelsPublicCreateNewGroupRequest {
    /// Code identifying the configuration template to use for this group.
    std::string configuration_code;
    /// Custom key-value attributes to store additional group metadata.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Human-readable description of the group.
    std::string group_description;
    /// URL or path to the group's icon image.
    std::string group_icon;
    /// Maximum number of members the group can have.
    int32_t group_max_member;
    /// Display name of the group.
    std::string group_name;
    /// Region where the group will operate.
    std::string group_region;
    models::ModelsGroupRule group_rules;
    /// Access type of the group. Valid values: OPEN, PRIVATE, PUBLIC.
    std::string group_type;
};
/// Paginated list of group configurations.
struct ModelsListConfigurationResponse {
    /// List of group configuration details for the current page.
    std::vector<models::ModelsGetGroupConfigurationResponse> data;
    models::ModelsPagination paging;
};
/// Full group details including configuration, members, and rule settings.
struct ModelsGroupResponse {
    /// Code identifying the configuration template used for this group.
    std::string configuration_code;
    /// Timestamp of group creation. Format: ISO 8601 (RFC 3339).
    std::string created_at;
    /// Custom key-value attributes the group admin defines to store additional group metadata.
    std::map<std::string, nlohmann::json> custom_attributes;
    /// Human-readable description of the group.
    std::string group_description;
    /// URL or path to the group's icon image.
    std::string group_icon;
    /// Unique identifier for the group.
    std::string group_id;
    /// Maximum number of members the group can have.
    int32_t group_max_member;
    /// List of users currently in the group.
    std::vector<models::ModelsGroupMember> group_members;
    /// Display name of the group.
    std::string group_name;
    /// Region where the group operates.
    std::string group_region;
    models::ModelsGroupRuleResponse group_rules;
    /// Access type of the group. Valid values: OPEN, PRIVATE, PUBLIC.
    std::string group_type;
};
/// Paginated list of groups.
struct ModelsGetGroupsListResponse {
    /// List of group details for the current page.
    std::vector<models::ModelsGroupResponse> data;
    models::ModelsPagination paging;
};
/// List of groups returned from a bulk fetch operation.
struct ModelsGetGroupsResponse {
    /// List of group details.
    std::vector<models::ModelsGroupResponse> data;
};

inline void from_json(nlohmann::json const& j, ModelsAssignRoleToMemberRequest& o)
{
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsAssignRoleToMemberRequest const& o)
{
    j = nlohmann::json{
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsCancelInvitationGroupResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsCancelInvitationGroupResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsGetGroupListRequest& o)
{
    if (j.contains("groupIDs") && !j.at("groupIDs").is_null())
        j.at("groupIDs").get_to(o.group_i_ds);
}
inline void to_json(nlohmann::json& j, ModelsGetGroupListRequest const& o)
{
    j = nlohmann::json{
        {"groupIDs", o.group_i_ds}};
}
inline void from_json(nlohmann::json const& j, ModelsGetUserGroupInformationResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("joinedAt") && !j.at("joinedAt").is_null())
        j.at("joinedAt").get_to(o.joined_at);
    if (j.contains("memberRoleId") && !j.at("memberRoleId").is_null())
        j.at("memberRoleId").get_to(o.member_role_id);
    if (j.contains("status") && !j.at("status").is_null())
        o.status = j.at("status").get<std::string>();
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsGetUserGroupInformationResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"joinedAt", o.joined_at},
        {"memberRoleId", o.member_role_id},
        {"userId", o.user_id}};
    if (o.status.has_value())
        j["status"] = o.status.value();
}
inline void from_json(nlohmann::json const& j, ModelsGroupMember& o)
{
    if (j.contains("memberRoleId") && !j.at("memberRoleId").is_null())
        j.at("memberRoleId").get_to(o.member_role_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsGroupMember const& o)
{
    j = nlohmann::json{
        {"memberRoleId", o.member_role_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsJoinGroupResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("status") && !j.at("status").is_null())
        j.at("status").get_to(o.status);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsJoinGroupResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"status", o.status},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsKickGroupMemberResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("kickedUserId") && !j.at("kickedUserId").is_null())
        j.at("kickedUserId").get_to(o.kicked_user_id);
}
inline void to_json(nlohmann::json& j, ModelsKickGroupMemberResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"kickedUserId", o.kicked_user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsLeaveGroupResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsLeaveGroupResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsMemberRequestGroupResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsMemberRequestGroupResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsMemberRequestResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("requestType") && !j.at("requestType").is_null())
        j.at("requestType").get_to(o.request_type);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsMemberRequestResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"requestType", o.request_type},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsPagination& o)
{
    if (j.contains("first") && !j.at("first").is_null())
        j.at("first").get_to(o.first);
    if (j.contains("last") && !j.at("last").is_null())
        j.at("last").get_to(o.last);
    if (j.contains("next") && !j.at("next").is_null())
        j.at("next").get_to(o.next);
    if (j.contains("previous") && !j.at("previous").is_null())
        j.at("previous").get_to(o.previous);
}
inline void to_json(nlohmann::json& j, ModelsPagination const& o)
{
    j = nlohmann::json{
        {"first", o.first},
        {"last", o.last},
        {"next", o.next},
        {"previous", o.previous}};
}
inline void from_json(nlohmann::json const& j, ModelsRemoveRoleFromMemberRequest& o)
{
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsRemoveRoleFromMemberRequest const& o)
{
    j = nlohmann::json{
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ModelsRolePermission& o)
{
    if (j.contains("action") && !j.at("action").is_null())
        j.at("action").get_to(o.action);
    if (j.contains("resourceName") && !j.at("resourceName").is_null())
        j.at("resourceName").get_to(o.resource_name);
}
inline void to_json(nlohmann::json& j, ModelsRolePermission const& o)
{
    j = nlohmann::json{
        {"action", o.action},
        {"resourceName", o.resource_name}};
}
inline void from_json(nlohmann::json const& j, ModelsRuleInformation& o)
{
    if (j.contains("ruleAttribute") && !j.at("ruleAttribute").is_null())
        j.at("ruleAttribute").get_to(o.rule_attribute);
    if (j.contains("ruleCriteria") && !j.at("ruleCriteria").is_null())
        j.at("ruleCriteria").get_to(o.rule_criteria);
    if (j.contains("ruleValue") && !j.at("ruleValue").is_null())
        j.at("ruleValue").get_to(o.rule_value);
}
inline void to_json(nlohmann::json& j, ModelsRuleInformation const& o)
{
    j = nlohmann::json{
        {"ruleAttribute", o.rule_attribute},
        {"ruleCriteria", o.rule_criteria},
        {"ruleValue", o.rule_value}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupConfigurationRequest& o)
{
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupConfigurationRequest const& o)
{
    j = nlohmann::json{
        {"description", o.description},
        {"groupMaxMember", o.group_max_member},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupCustomAttributesRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupCustomAttributesRequest const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupCustomRuleRequest& o)
{
    if (j.contains("groupCustomRule") && !j.at("groupCustomRule").is_null())
        j.at("groupCustomRule").get_to(o.group_custom_rule);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupCustomRuleRequest const& o)
{
    j = nlohmann::json{
        {"groupCustomRule", o.group_custom_rule}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateMemberRoleRequest& o)
{
    if (j.contains("memberRoleName") && !j.at("memberRoleName").is_null())
        j.at("memberRoleName").get_to(o.member_role_name);
}
inline void to_json(nlohmann::json& j, ModelsUpdateMemberRoleRequest const& o)
{
    j = nlohmann::json{
        {"memberRoleName", o.member_role_name}};
}
inline void from_json(nlohmann::json const& j, ModelsUserInvitationResponse& o)
{
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("userId") && !j.at("userId").is_null())
        j.at("userId").get_to(o.user_id);
}
inline void to_json(nlohmann::json& j, ModelsUserInvitationResponse const& o)
{
    j = nlohmann::json{
        {"groupId", o.group_id},
        {"userId", o.user_id}};
}
inline void from_json(nlohmann::json const& j, ResponseErrorResponse& o)
{
    if (j.contains("errorCode") && !j.at("errorCode").is_null())
        j.at("errorCode").get_to(o.error_code);
    if (j.contains("errorMessage") && !j.at("errorMessage").is_null())
        j.at("errorMessage").get_to(o.error_message);
}
inline void to_json(nlohmann::json& j, ResponseErrorResponse const& o)
{
    j = nlohmann::json{
        {"errorCode", o.error_code},
        {"errorMessage", o.error_message}};
}
inline void from_json(nlohmann::json const& j, ModelsGetGroupMemberListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetGroupMemberListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetMemberRequestsListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetMemberRequestsListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateMemberRoleRequest& o)
{
    if (j.contains("memberRoleName") && !j.at("memberRoleName").is_null())
        j.at("memberRoleName").get_to(o.member_role_name);
    if (j.contains("memberRolePermissions") && !j.at("memberRolePermissions").is_null())
        j.at("memberRolePermissions").get_to(o.member_role_permissions);
}
inline void to_json(nlohmann::json& j, ModelsCreateMemberRoleRequest const& o)
{
    j = nlohmann::json{
        {"memberRoleName", o.member_role_name},
        {"memberRolePermissions", o.member_role_permissions}};
}
inline void from_json(nlohmann::json const& j, ModelsMemberRoleResponse& o)
{
    if (j.contains("memberRoleId") && !j.at("memberRoleId").is_null())
        j.at("memberRoleId").get_to(o.member_role_id);
    if (j.contains("memberRoleName") && !j.at("memberRoleName").is_null())
        j.at("memberRoleName").get_to(o.member_role_name);
    if (j.contains("memberRolePermissions") && !j.at("memberRolePermissions").is_null())
        j.at("memberRolePermissions").get_to(o.member_role_permissions);
}
inline void to_json(nlohmann::json& j, ModelsMemberRoleResponse const& o)
{
    j = nlohmann::json{
        {"memberRoleId", o.member_role_id},
        {"memberRoleName", o.member_role_name},
        {"memberRolePermissions", o.member_role_permissions}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateMemberRolePermissionsRequest& o)
{
    if (j.contains("memberRolePermissions") && !j.at("memberRolePermissions").is_null())
        j.at("memberRolePermissions").get_to(o.member_role_permissions);
}
inline void to_json(nlohmann::json& j, ModelsUpdateMemberRolePermissionsRequest const& o)
{
    j = nlohmann::json{
        {"memberRolePermissions", o.member_role_permissions}};
}
inline void from_json(nlohmann::json const& j, ModelsRule& o)
{
    if (j.contains("allowedAction") && !j.at("allowedAction").is_null())
        j.at("allowedAction").get_to(o.allowed_action);
    if (j.contains("ruleDetail") && !j.at("ruleDetail").is_null())
        j.at("ruleDetail").get_to(o.rule_detail);
}
inline void to_json(nlohmann::json& j, ModelsRule const& o)
{
    j = nlohmann::json{
        {"allowedAction", o.allowed_action},
        {"ruleDetail", o.rule_detail}};
}
inline void from_json(nlohmann::json const& j, ModelsRuleResponse& o)
{
    if (j.contains("allowedAction") && !j.at("allowedAction").is_null())
        j.at("allowedAction").get_to(o.allowed_action);
    if (j.contains("ruleDetail") && !j.at("ruleDetail").is_null())
        j.at("ruleDetail").get_to(o.rule_detail);
}
inline void to_json(nlohmann::json& j, ModelsRuleResponse const& o)
{
    j = nlohmann::json{
        {"allowedAction", o.allowed_action},
        {"ruleDetail", o.rule_detail}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupConfigurationGlobalRulesRequest& o)
{
    if (j.contains("ruleDetail") && !j.at("ruleDetail").is_null())
        j.at("ruleDetail").get_to(o.rule_detail);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupConfigurationGlobalRulesRequest const& o)
{
    j = nlohmann::json{
        {"ruleDetail", o.rule_detail}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupPredefinedRuleRequest& o)
{
    if (j.contains("ruleDetail") && !j.at("ruleDetail").is_null())
        j.at("ruleDetail").get_to(o.rule_detail);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupPredefinedRuleRequest const& o)
{
    j = nlohmann::json{
        {"ruleDetail", o.rule_detail}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupRequest& o)
{
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("groupDescription") && !j.at("groupDescription").is_null())
        j.at("groupDescription").get_to(o.group_description);
    if (j.contains("groupIcon") && !j.at("groupIcon").is_null())
        j.at("groupIcon").get_to(o.group_icon);
    if (j.contains("groupName") && !j.at("groupName").is_null())
        j.at("groupName").get_to(o.group_name);
    if (j.contains("groupRegion") && !j.at("groupRegion").is_null())
        j.at("groupRegion").get_to(o.group_region);
    if (j.contains("groupType") && !j.at("groupType").is_null())
        j.at("groupType").get_to(o.group_type);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupRequest const& o)
{
    j = nlohmann::json{
        {"customAttributes", o.custom_attributes},
        {"groupDescription", o.group_description},
        {"groupIcon", o.group_icon},
        {"groupName", o.group_name},
        {"groupRegion", o.group_region},
        {"groupType", o.group_type}};
}
inline void from_json(nlohmann::json const& j, ModelsGetMemberRolesListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetMemberRolesListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateGroupConfigurationRequest& o)
{
    if (j.contains("allowMultiple") && !j.at("allowMultiple").is_null())
        j.at("allowMultiple").get_to(o.allow_multiple);
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("globalRules") && !j.at("globalRules").is_null())
        j.at("globalRules").get_to(o.global_rules);
    if (j.contains("groupAdminRoleId") && !j.at("groupAdminRoleId").is_null())
        j.at("groupAdminRoleId").get_to(o.group_admin_role_id);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupMemberRoleId") && !j.at("groupMemberRoleId").is_null())
        j.at("groupMemberRoleId").get_to(o.group_member_role_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsCreateGroupConfigurationRequest const& o)
{
    j = nlohmann::json{
        {"allowMultiple", o.allow_multiple},
        {"configurationCode", o.configuration_code},
        {"description", o.description},
        {"globalRules", o.global_rules},
        {"groupAdminRoleId", o.group_admin_role_id},
        {"groupMaxMember", o.group_max_member},
        {"groupMemberRoleId", o.group_member_role_id},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsGroupRule& o)
{
    if (j.contains("groupCustomRule") && !j.at("groupCustomRule").is_null())
        j.at("groupCustomRule").get_to(o.group_custom_rule);
    if (j.contains("groupPredefinedRules") && !j.at("groupPredefinedRules").is_null())
        j.at("groupPredefinedRules").get_to(o.group_predefined_rules);
}
inline void to_json(nlohmann::json& j, ModelsGroupRule const& o)
{
    j = nlohmann::json{
        {"groupCustomRule", o.group_custom_rule},
        {"groupPredefinedRules", o.group_predefined_rules}};
}
inline void from_json(nlohmann::json const& j, ModelsCreateGroupConfigurationResponse& o)
{
    if (j.contains("allowMultiple") && !j.at("allowMultiple").is_null())
        j.at("allowMultiple").get_to(o.allow_multiple);
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("globalRules") && !j.at("globalRules").is_null())
        j.at("globalRules").get_to(o.global_rules);
    if (j.contains("groupAdminRoleId") && !j.at("groupAdminRoleId").is_null())
        j.at("groupAdminRoleId").get_to(o.group_admin_role_id);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupMemberRoleId") && !j.at("groupMemberRoleId").is_null())
        j.at("groupMemberRoleId").get_to(o.group_member_role_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsCreateGroupConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"allowMultiple", o.allow_multiple},
        {"configurationCode", o.configuration_code},
        {"description", o.description},
        {"globalRules", o.global_rules},
        {"groupAdminRoleId", o.group_admin_role_id},
        {"groupMaxMember", o.group_max_member},
        {"groupMemberRoleId", o.group_member_role_id},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsGetGroupConfigurationResponse& o)
{
    if (j.contains("allowMultiple") && !j.at("allowMultiple").is_null())
        j.at("allowMultiple").get_to(o.allow_multiple);
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("globalRules") && !j.at("globalRules").is_null())
        j.at("globalRules").get_to(o.global_rules);
    if (j.contains("groupAdminRoleId") && !j.at("groupAdminRoleId").is_null())
        j.at("groupAdminRoleId").get_to(o.group_admin_role_id);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupMemberRoleId") && !j.at("groupMemberRoleId").is_null())
        j.at("groupMemberRoleId").get_to(o.group_member_role_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
    if (j.contains("namespace") && !j.at("namespace").is_null())
        j.at("namespace").get_to(o.namespace_);
}
inline void to_json(nlohmann::json& j, ModelsGetGroupConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"allowMultiple", o.allow_multiple},
        {"configurationCode", o.configuration_code},
        {"description", o.description},
        {"globalRules", o.global_rules},
        {"groupAdminRoleId", o.group_admin_role_id},
        {"groupMaxMember", o.group_max_member},
        {"groupMemberRoleId", o.group_member_role_id},
        {"name", o.name},
        {"namespace", o.namespace_}};
}
inline void from_json(nlohmann::json const& j, ModelsGroupRuleResponse& o)
{
    if (j.contains("groupCustomRule") && !j.at("groupCustomRule").is_null())
        j.at("groupCustomRule").get_to(o.group_custom_rule);
    if (j.contains("groupPredefinedRules") && !j.at("groupPredefinedRules").is_null())
        j.at("groupPredefinedRules").get_to(o.group_predefined_rules);
}
inline void to_json(nlohmann::json& j, ModelsGroupRuleResponse const& o)
{
    j = nlohmann::json{
        {"groupCustomRule", o.group_custom_rule},
        {"groupPredefinedRules", o.group_predefined_rules}};
}
inline void from_json(nlohmann::json const& j, ModelsUpdateGroupConfigurationResponse& o)
{
    if (j.contains("allowMultiple") && !j.at("allowMultiple").is_null())
        j.at("allowMultiple").get_to(o.allow_multiple);
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("description") && !j.at("description").is_null())
        j.at("description").get_to(o.description);
    if (j.contains("globalRules") && !j.at("globalRules").is_null())
        j.at("globalRules").get_to(o.global_rules);
    if (j.contains("groupAdminRoleId") && !j.at("groupAdminRoleId").is_null())
        j.at("groupAdminRoleId").get_to(o.group_admin_role_id);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupMemberRoleId") && !j.at("groupMemberRoleId").is_null())
        j.at("groupMemberRoleId").get_to(o.group_member_role_id);
    if (j.contains("name") && !j.at("name").is_null())
        j.at("name").get_to(o.name);
}
inline void to_json(nlohmann::json& j, ModelsUpdateGroupConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"allowMultiple", o.allow_multiple},
        {"configurationCode", o.configuration_code},
        {"description", o.description},
        {"globalRules", o.global_rules},
        {"groupAdminRoleId", o.group_admin_role_id},
        {"groupMaxMember", o.group_max_member},
        {"groupMemberRoleId", o.group_member_role_id},
        {"name", o.name}};
}
inline void from_json(nlohmann::json const& j, ModelsPublicCreateNewGroupRequest& o)
{
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("groupDescription") && !j.at("groupDescription").is_null())
        j.at("groupDescription").get_to(o.group_description);
    if (j.contains("groupIcon") && !j.at("groupIcon").is_null())
        j.at("groupIcon").get_to(o.group_icon);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupName") && !j.at("groupName").is_null())
        j.at("groupName").get_to(o.group_name);
    if (j.contains("groupRegion") && !j.at("groupRegion").is_null())
        j.at("groupRegion").get_to(o.group_region);
    if (j.contains("groupRules") && !j.at("groupRules").is_null())
        j.at("groupRules").get_to(o.group_rules);
    if (j.contains("groupType") && !j.at("groupType").is_null())
        j.at("groupType").get_to(o.group_type);
}
inline void to_json(nlohmann::json& j, ModelsPublicCreateNewGroupRequest const& o)
{
    j = nlohmann::json{
        {"configurationCode", o.configuration_code},
        {"customAttributes", o.custom_attributes},
        {"groupDescription", o.group_description},
        {"groupIcon", o.group_icon},
        {"groupMaxMember", o.group_max_member},
        {"groupName", o.group_name},
        {"groupRegion", o.group_region},
        {"groupRules", o.group_rules},
        {"groupType", o.group_type}};
}
inline void from_json(nlohmann::json const& j, ModelsListConfigurationResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsListConfigurationResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGroupResponse& o)
{
    if (j.contains("configurationCode") && !j.at("configurationCode").is_null())
        j.at("configurationCode").get_to(o.configuration_code);
    if (j.contains("createdAt") && !j.at("createdAt").is_null())
        j.at("createdAt").get_to(o.created_at);
    if (j.contains("customAttributes") && !j.at("customAttributes").is_null())
        j.at("customAttributes").get_to(o.custom_attributes);
    if (j.contains("groupDescription") && !j.at("groupDescription").is_null())
        j.at("groupDescription").get_to(o.group_description);
    if (j.contains("groupIcon") && !j.at("groupIcon").is_null())
        j.at("groupIcon").get_to(o.group_icon);
    if (j.contains("groupId") && !j.at("groupId").is_null())
        j.at("groupId").get_to(o.group_id);
    if (j.contains("groupMaxMember") && !j.at("groupMaxMember").is_null())
        j.at("groupMaxMember").get_to(o.group_max_member);
    if (j.contains("groupMembers") && !j.at("groupMembers").is_null())
        j.at("groupMembers").get_to(o.group_members);
    if (j.contains("groupName") && !j.at("groupName").is_null())
        j.at("groupName").get_to(o.group_name);
    if (j.contains("groupRegion") && !j.at("groupRegion").is_null())
        j.at("groupRegion").get_to(o.group_region);
    if (j.contains("groupRules") && !j.at("groupRules").is_null())
        j.at("groupRules").get_to(o.group_rules);
    if (j.contains("groupType") && !j.at("groupType").is_null())
        j.at("groupType").get_to(o.group_type);
}
inline void to_json(nlohmann::json& j, ModelsGroupResponse const& o)
{
    j = nlohmann::json{
        {"configurationCode", o.configuration_code},
        {"createdAt", o.created_at},
        {"customAttributes", o.custom_attributes},
        {"groupDescription", o.group_description},
        {"groupIcon", o.group_icon},
        {"groupId", o.group_id},
        {"groupMaxMember", o.group_max_member},
        {"groupMembers", o.group_members},
        {"groupName", o.group_name},
        {"groupRegion", o.group_region},
        {"groupRules", o.group_rules},
        {"groupType", o.group_type}};
}
inline void from_json(nlohmann::json const& j, ModelsGetGroupsListResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
    if (j.contains("paging") && !j.at("paging").is_null())
        j.at("paging").get_to(o.paging);
}
inline void to_json(nlohmann::json& j, ModelsGetGroupsListResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data},
        {"paging", o.paging}};
}
inline void from_json(nlohmann::json const& j, ModelsGetGroupsResponse& o)
{
    if (j.contains("data") && !j.at("data").is_null())
        j.at("data").get_to(o.data);
}
inline void to_json(nlohmann::json& j, ModelsGetGroupsResponse const& o)
{
    j = nlohmann::json{
        {"data", o.data}};
}

} // namespace accelbyte::group::models

#endif // !ACCELBYTE_GROUP_MODELS_H_